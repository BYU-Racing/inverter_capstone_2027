import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation, PillowWriter

from waveform import Waveform


if __name__ == "__main__":
    f_s = 1e6       # sample rate, Hz
    T = 0.1         # duration, s
    f_exc = 10e3    # carrier, Hz
    f_max = 100.0   # electrical frequency at t = T, Hz
    n_periods = 3   # carrier periods shown on screen
    step = 10       # carrier periods advanced per frame

    t = np.arange(0, T, 1 / f_s)

    # Electrical frequency ramps linearly from 0 to f_max over T
    def f_elec(t):
        return f_max * t / T

    sin_theta = Waveform(amplitude=1.0, freq=f_elec)(t)
    cos_theta = Waveform(amplitude=1.0, freq=f_elec, phase=np.pi / 2)(t)
    carrier = Waveform(amplitude=1.0, freq=f_exc)(t)

    y_sin = sin_theta * carrier
    y_cos = cos_theta * carrier

    # Window starts on a carrier period boundary so the carrier stays still on screen
    samples_per_period = round(f_s / f_exc)
    window = n_periods * samples_per_period
    starts = np.arange(0, len(t) - window, step * samples_per_period)
    t_window = t[:window] * 1e6

    # Demodulate each window: theta = atan2(sum x1[n] S[n], sum x2[n] S[n]) over M samples
    M = window
    theta_est = np.array([np.arctan2(np.sum(y_sin[i:i + M] * carrier[i:i + M]),
                                     np.sum(y_cos[i:i + M] * carrier[i:i + M])) for i in starts])
    t_est = t[starts + M // 2]  # each estimate is an average over its window

    theta_true = np.arctan2(sin_theta, cos_theta)
    theta_true[1:][np.abs(np.diff(theta_true)) > np.pi] = np.nan  # don't draw the wrap jumps

    fig, (ax_f, ax_y, ax_theta) = plt.subplots(3, 1, figsize=(10, 9))

    line_sin, = ax_y.plot(t_window, y_sin[:window], linewidth=1.5,
                          label=r"$\sin(\theta(t))\,\sin(2\pi f t)$")
    line_cos, = ax_y.plot(t_window, y_cos[:window], linewidth=1.5,
                          label=r"$\cos(\theta(t))\,\sin(2\pi f t)$")
    ax_y.set_xlim(t_window[0], t_window[-1])
    ax_y.set_ylim(-1.1, 1.6)  # headroom for the legend
    ax_y.set_xlabel(r"Time within window ($\mu$s)")
    ax_y.legend(loc="upper right", ncols=2)
    ax_y.grid(True, alpha=0.3)

    ax_theta.plot(t * 1e3, theta_true, color="0.6", linewidth=1, label=r"True $\theta$")
    line_est, = ax_theta.plot([], [], linestyle="none", marker="o", markersize=4,
                              label=r"atan2 estimate $\hat\theta$")
    ax_theta.set_xlim(-0.05 * T * 1e3, 1.05 * T * 1e3)
    ax_theta.set_ylim(-np.pi - 0.3, np.pi + 1.5)  # headroom for the legend
    ax_theta.set_yticks([-np.pi, -np.pi / 2, 0, np.pi / 2, np.pi],
                        [r"$-\pi$", r"$-\pi/2$", "0", r"$\pi/2$", r"$\pi$"])
    ax_theta.set_xlabel("Time (ms)")
    ax_theta.set_ylabel(r"$\theta$ (rad)")
    ax_theta.legend(loc="upper right", ncols=2)
    ax_theta.grid(True, alpha=0.3)

    ax_f.plot(t * 1e3, f_elec(t), linewidth=1.5)
    cursor = ax_f.axvline(0, color="0.3", linestyle="--", linewidth=1)
    ax_f.set_xlabel("Time (ms)")
    ax_f.set_ylabel("Electrical frequency (Hz)")
    ax_f.grid(True, alpha=0.3)

    # Inside an axes so blitting redraws it
    title = ax_f.text(0.01, 0.95, "", transform=ax_f.transAxes, ha="left", va="top",
                      bbox=dict(facecolor="white", edgecolor="0.8"))
    fig.tight_layout()

    def update(k):
        i = starts[k]
        window_slice = slice(i, i + window)
        line_est.set_data(t_est[:k + 1] * 1e3, theta_est[:k + 1])
        line_sin.set_ydata(y_sin[window_slice])
        line_cos.set_ydata(y_cos[window_slice])
        cursor.set_xdata([t[i] * 1e3])
        title.set_text(f"t = {t[i] * 1e3:5.1f} ms,  electrical frequency = {f_elec(t[i]):5.1f} Hz")
        return line_sin, line_cos, line_est, cursor, title

    ani = FuncAnimation(fig, update, frames=len(starts), interval=20, blit=True)
    ani.save("chirp.gif", writer=PillowWriter(fps=15), dpi=100)
    plt.show()
