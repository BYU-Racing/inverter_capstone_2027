from dataclasses import dataclass, field
from typing import Callable, Literal

import numpy as np
from scipy import integrate, signal

# List of waveforms
Shape = Literal["sine", "square", "ramp"]


@dataclass
class Waveform:
    """ Periodic test signal with optional DC offset and Gaussian noise.
    Attributes:
        amplitude: Peak value before offset is added.
        freq: Frequency in Hz, either a constant or a function of time
            f(t) -> Hz for a varying frequency (e.g. motor speed ramp).
        shape: "sine", "square", or "ramp".
        phase: Phase shift in radians.
        offset: DC level added after scaling.
        duty: Square only: fraction of each period spent high, 0..1.
        noise_std: Std dev of Gaussian noise added by __call__.
        rng: Random generator for the noise. Pass
            np.random.default_rng(seed) for repeatable noise.

    Example:
        sine = Waveform(amplitude=1.0, freq=10e3, noise_std=0.05)
        t = np.arange(0, 1e-3, 1 / 1e6)
        y = sine(t)

        # Electrical angle of a motor accelerating from 0 to 500 Hz in 1 s
        angle = Waveform(amplitude=np.pi, freq=lambda t: 500 * t, shape="ramp")
    """

    amplitude: float
    freq: float | Callable[[np.ndarray], np.ndarray]  # Hz, or f(t) -> Hz
    shape: Shape = "sine"   # choose from sine, square, triangle, or ramp
    phase: float = 0.0      # rad
    offset: float = 0.0     # DC offset
    duty: float = 0.5       # square only: fraction of period high, 0..1
    noise_std: float = 0.0  # std dev of additive Gaussian noise
    rng: np.random.Generator = field(default_factory=np.random.default_rng)

    def generate_clean_waveform(self, t: np.ndarray) -> np.ndarray:
        """ Generate the clean (noiseless) waveform at each time in t.
        Args:
            t: Time samples in seconds, e.g. np.arange(0, T, 1 / fs).

        Returns:
            Waveform values, same length as t, scaled by amplitude and
            shifted by offset.

        Raises:
            ValueError: If shape is not "sine", "square", or "ramp".
        """

        if callable(self.freq):
            # Phase is the integral of frequency, so it stays continuous as freq changes
            arg = 2 * np.pi * integrate.cumulative_trapezoid(self.freq(t), t, initial=0.0) + self.phase
        else:
            arg = 2 * np.pi * self.freq * t + self.phase
        match self.shape:
            case "sine":
                y = np.sin(arg)
            case "square":
                y = signal.square(arg, duty=self.duty)
            case "ramp":
                y = signal.sawtooth(arg, width=1.0)
            case _:
                raise ValueError(f"unknown shape: {self.shape!r}")
        return self.amplitude * y + self.offset

    def __call__(self, t: np.ndarray) -> np.ndarray:
        """ Generate the waveform with noise at each time in t, e.g. wave(t).
        Args:
            t: Time samples in seconds, e.g. np.arange(0, T, 1 / fs).

        Returns:
            Clean waveform plus Gaussian noise with std dev noise_std,
            same length as t.

        Raises:
            ValueError: If shape is not "sine", "square", or "ramp".
        """

        return self.generate_clean_waveform(t) + self.rng.normal(0.0, self.noise_std, size=t.shape)


def pwm(reference: np.ndarray, carrier: np.ndarray,
        high: float = 1.0, low: float = 0.0) -> np.ndarray:
    """ Generate a PWM signal by comparing a reference against a carrier.
    Args:
        reference: Signal the PWM duty cycle follows, e.g. a sine.
        carrier: Ramp or triangle setting the PWM frequency, same length
            and range as reference.
        high: Output value where reference > carrier.
        low: Output value everywhere else.

    Returns:
        PWM signal containing only high and low values, same length as
        reference.
    """

    return np.where(reference > carrier, high, low)


