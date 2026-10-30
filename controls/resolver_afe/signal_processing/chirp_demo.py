import matplotlib.pyplot as plt
import numpy as np

from waveform import Waveform


if __name__ == "__main__":
    f_s = 1e6       # sample rate, Hz
    T = 0.1         # duration, s
    f_exc = 10e3    # carrier, Hz
    f_max = 100.0   # electrical frequency at t = T, Hz

    t = np.arange(0, T, 1 / f_s)

    # Electrical frequency ramps linearly from 0 to f_max over T
    def f_elec(t):
        return f_max * t / T

    sin_theta = Waveform(amplitude=1.0, freq=f_elec)
    cos_theta = Waveform(amplitude=1.0, freq=f_elec, phase=np.pi / 2)
    carrier = Waveform(amplitude=1.0, freq=f_exc)

    y_sin = sin_theta(t) * carrier(t)
    y_cos = cos_theta(t) * carrier(t)

    fig, (ax_f, ax_theta, ax_sin, ax_cos) = plt.subplots(4, 1, sharex=True, figsize=(10, 10))

    ax_f.plot(t * 1e3, f_elec(t), linewidth=1.5)
    ax_f.set_ylabel("Electrical frequency (Hz)")
    ax_f.set_title("Electrical frequency vs time")
    ax_f.grid(True, alpha=0.3)

    ax_theta.plot(t * 1e3, sin_theta(t), linewidth=1.5, label=r"$\sin(\theta(t))$")
    ax_theta.plot(t * 1e3, cos_theta(t), linewidth=1.5, label=r"$\cos(\theta(t))$")
    ax_theta.legend(loc="lower left")
    ax_theta.set_title(f"Resolver angle, ramping 0 to {f_max:.0f} Hz")

    for ax, y, env, label in ((ax_sin, y_sin, sin_theta(t), r"$\sin(\theta(t))\,\sin(2\pi f t)$"),
                              (ax_cos, y_cos, cos_theta(t), r"$\cos(\theta(t))\,\sin(2\pi f t)$")):
        ax.plot(t * 1e3, y, linewidth=0.5)
        ax.plot(t * 1e3, env, color="0.3", linestyle="--", linewidth=1)
        ax.plot(t * 1e3, -env, color="0.3", linestyle="--", linewidth=1)
        ax.set_ylabel(label)

    ax_sin.set_title(f"Modulated by {f_exc / 1e3:.0f} kHz carrier (dashed: envelope)")
    ax_cos.set_xlabel("Time (ms)")

    for ax in (ax_theta, ax_sin, ax_cos):
        ax.grid(True, alpha=0.3)
        ax.set_ylim(-1.1, 1.1)

    fig.tight_layout()
    plt.show()
