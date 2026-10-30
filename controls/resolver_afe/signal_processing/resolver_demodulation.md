# Resolver Signal Processing

This walks through the signal chain simulated in `chirp_animation.py`: generating resolver signals for a motor with a ramping speed, then recovering the rotor's electrical angle from them by synchronous demodulation and `atan2`.

Parameters used in the simulation:

| Symbol | Value | Meaning |
|---|---|---|
| `f_s` | 1 MHz | ADC sample rate |
| `T` | 0.1 s | Simulation length |
| `f_exc` | 10 kHz | Excitation (carrier) frequency |
| `f_max` | 100 Hz | Electrical frequency reached at `t = T` |
| `M` | 300 samples | Demodulation window (3 carrier periods) |
| hop | 1000 samples | Spacing between angle estimates (10 carrier periods) |

---

## 1. Time base

Build the sample times from the sample rate:

```python
t = np.arange(0, T, 1 / f_s)
```

`t[n] = n / f_s`. Every later signal is an array the same length as `t`, so sample `n` of any signal lines up with sample `n` of every other.

---

## 2. Rotor angle from a varying frequency

The test case is a motor accelerating: electrical frequency ramps linearly from 0 to `f_max` over `T`.

```python
def f_elec(t):
    return f_max * t / T
```

The angle is the **integral of frequency**, not `2π·f(t)·t`:

$$\theta(t) = 2\pi \int_0^t f_{elec}(\tau)\,d\tau + \phi_0$$

Writing `2π·f(t)·t` is wrong when `f` changes, since it implies a frequency of `f(t) + t·f'(t)` and creates jumps in phase. Integrating keeps the phase continuous. Numerically, use a cumulative trapezoid sum:

```python
from scipy import integrate

theta = 2 * np.pi * integrate.cumulative_trapezoid(f_elec(t), t, initial=0.0) + phase
```

`initial=0.0` makes the output the same length as `t` and starts the angle at zero. For a linear ramp this has the closed form `θ(t) = π·f_max·t²/T`, which you can use to check the numeric version.

---

## 3. Resolver output envelopes

A resolver's two secondary windings produce amplitudes proportional to `sin θ` and `cos θ`:

```python
sin_theta = np.sin(theta)
cos_theta = np.sin(theta + np.pi / 2)   # same as np.cos(theta)
```

In `chirp_animation.py` both come from `Waveform`, with the cosine made as a sine with a `π/2` phase offset. Both use the same `f_elec`, so they share one integrated angle.

---

## 4. Excitation carrier

The resolver primary is driven with a fixed-frequency sine:

```python
carrier = np.sin(2 * np.pi * f_exc * t)
```

`f_exc` should be well above the highest electrical frequency (10 kHz vs. 100 Hz here) so that `θ` barely changes during one carrier period.

---

## 5. Modulation (what the resolver does)

Each secondary output is its envelope multiplied by the carrier, i.e. amplitude modulation with a suppressed carrier:

```python
y_sin = sin_theta * carrier    # x1[n] = sin(θ[n]) · S[n]
y_cos = cos_theta * carrier    # x2[n] = cos(θ[n]) · S[n]
```

These two arrays are what the ADC would sample. Everything after this point is the demodulator, which only sees `y_sin`, `y_cos`, and the known `carrier`.

---

## 6. Carrier-aligned windows

Demodulation sums over a block of `M` samples. Pick `M` as a whole number of carrier periods:

```python
samples_per_period = round(f_s / f_exc)   # 100
M = n_periods * samples_per_period        # 300
```

This matters because the demodulator relies on

$$\sum_{n=0}^{M-1} \sin^2(2\pi f_{exc} n / f_s) = \frac{M}{2}$$

which is exact only over whole periods. With a partial period, the result picks up a ripple that depends on where the window starts. Pick `f_s / f_exc` to be an integer so the periods line up with samples.

Window start indices are also stepped by whole carrier periods:

```python
hop = step * samples_per_period           # 1000 samples -> one estimate per 1 ms
starts = np.arange(0, len(t) - M, hop)
```

`hop` sets the angle update rate (`f_s / hop` = 1 kHz here). `M` sets how many samples are averaged per estimate. They are independent: `hop < M` gives overlapping windows and faster updates.

---

## 7. Synchronous demodulation

For each window starting at `i`, multiply each channel by the reference carrier and sum:

```python
X1 = np.sum(y_sin[i:i + M] * carrier[i:i + M])
X2 = np.sum(y_cos[i:i + M] * carrier[i:i + M])
```

If `θ` is roughly constant over the window:

$$X_1 = \sin\theta \sum S[n]^2 \approx \frac{M}{2}\sin\theta, \qquad X_2 \approx \frac{M}{2}\cos\theta$$

Multiplying by the carrier shifts the signal back to baseband (DC) plus a component at `2·f_exc`. Summing over whole periods acts as a low-pass filter that removes the `2·f_exc` term exactly. It also averages out noise that isn't correlated with the carrier.

Implementation notes:

- **Reference phase must match.** The reference `S[n]` must be in phase with the carrier as it actually arrives at the ADC. Any phase shift `φ` from the resolver or the analog front end scales both sums by `cos φ`. That cancels in step 8, but it reduces SNR, and at `φ = 90°` both sums go to zero. On hardware, measure the phase shift and offset the reference to match.
- **The gain doesn't need to be known.** The `M/2` factor, the excitation amplitude, and the resolver's transformation ratio scale both channels equally and cancel in `atan2`.
- **On a microcontroller** this is a multiply-accumulate per sample per channel. The reference sine can be a lookup table of `samples_per_period` entries indexed by `n mod samples_per_period`.

---

## 8. Angle from `atan2`

```python
theta_est = np.arctan2(X1, X2)
```

`atan2(sin, cos)` uses the signs of both arguments to return the full-circle angle in `(-π, π]`. Plain `arctan(X1/X2)` only covers `(-π/2, π/2)` and fails when `X2 = 0`. Argument order matters: sine first, cosine second.

The full loop:

```python
theta_est = np.array([
    np.arctan2(np.sum(y_sin[i:i + M] * carrier[i:i + M]),
               np.sum(y_cos[i:i + M] * carrier[i:i + M]))
    for i in starts
])
```

---

## 9. Timestamping each estimate

Each estimate is an average of `θ` over its window, so it best represents the **center** of the window rather than its start:

```python
t_est = t[starts + M // 2]
```

This is a fixed delay of `M / (2·f_s)` (150 µs here) between when the samples arrive and the angle they report. A control loop using `θ̂` should compensate for it, e.g. `θ̂ + 2π·f_elec·delay`, or at least account for it in the loop design.

Assuming `θ` is constant also gets less accurate as speed rises. Over one window the angle moves by `2π·f_elec·M/f_s`, about 0.19 rad at 100 Hz with `M = 300`. A shorter `M` reduces this smearing and the delay but averages fewer samples, so the estimate is noisier.

---

## 10. Checking against the true angle

To validate, wrap the true angle into the same range as the estimate:

```python
theta_true = np.arctan2(sin_theta, cos_theta)
```

Don't compare by subtracting directly. Near `±π` a small error looks like a `2π` jump. Wrap the difference:

```python
idx = starts + M // 2
err = np.angle(np.exp(1j * (theta_est - theta_true[idx])))
```

`err` is in `(-π, π]` and is the true angular error.
