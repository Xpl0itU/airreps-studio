"""Procedural acoustic environments + the constant reference music signal.

Every environment is synthesised from a fixed seed (fully deterministic)
from a documented recipe: a spectral profile (which frequencies dominate)
plus a temporal structure (modulation, bursts, events). Levels are model
levels "at the unoccluded ear", chosen to preserve the real-world
ordering (subway > street > office > empty room); they are not field
recordings and are not calibrated SPL.

The reference programme is a fixed procedural music-like signal (harmonic
chord pad + bass line, RMS -23 dBFS), identical for every environment so
variants compare cleanly.
"""
import numpy as np

from .model import SR, N, interp_curve_db

T = np.arange(N) / SR


def _shaped_noise(rng, profile):
    """White noise shaped by a (freq, dB) spectral profile."""
    x = rng.standard_normal(N)
    X = np.fft.rfft(x)
    freqs = np.fft.rfftfreq(N, 1.0 / SR)
    gain = 10.0 ** (interp_curve_db(freqs, profile) / 20.0)
    return np.fft.irfft(X * gain, N)


def _set_rms(x, target_db):
    rms = np.sqrt(np.mean(x ** 2))
    return x * (10.0 ** (target_db / 20.0) / max(rms, 1e-12))


def _am(x, rate_hz, depth, phase=0.0):
    return x * (1.0 - depth + depth * (0.5 + 0.5 * np.sin(2 * np.pi * rate_hz * T + phase)))


def _burst(x, t0, dur, sig):
    """Add signal `sig` (array) into x at time t0 (seconds)."""
    i0 = int(t0 * SR)
    i1 = min(N, i0 + len(sig))
    if i0 < N:
        x[i0:i1] += sig[: i1 - i0]
    return x


def _decay_burst(rng, dur, profile, level=0.5):
    n = int(dur * SR)
    t = np.arange(n) / SR
    raw = rng.standard_normal(n)
    X = np.fft.rfft(raw)
    freqs = np.fft.rfftfreq(n, 1.0 / SR)
    gain = 10.0 ** (interp_curve_db(freqs, profile) / 20.0)
    y = np.fft.irfft(X * gain, n)
    y *= np.exp(-t / (dur / 3.0))
    peak = np.max(np.abs(y)) + 1e-12
    return y * (level / peak)


def _tone_burst(freq, dur, level=0.2, sweep_to=None, decay=True):
    n = int(dur * SR)
    t = np.arange(n) / SR
    if sweep_to:
        f = freq + (sweep_to - freq) * (t / dur)
        ph = 2 * np.pi * np.cumsum(f) / SR
        y = np.sin(ph)
    else:
        y = np.sin(2 * np.pi * freq * t)
    if decay:
        y = y * np.exp(-t / (dur / 2.5))
    return y * level


# ---------------------------------------------------------------------------
# Reference programme (constant across all tests)
# ---------------------------------------------------------------------------

def reference_music(seed=1234):
    """Harmonic chord pad (Am - F - C - G) + bass, RMS -23 dBFS."""
    rng = np.random.default_rng(seed)
    y = np.zeros(N)
    chords = [(110.00, 220.00, 261.63), (87.31, 174.61, 220.00),
              (130.81, 261.63, 329.63), (98.00, 196.00, 246.94)]
    seg = N // 4
    for i, (root, third, fifth) in enumerate(chords):
        t = np.arange(seg) / SR
        env = np.minimum(1.0, t / 0.05) * np.minimum(1.0, (seg / SR - t) / 0.08)
        for f in (root, third, fifth):
            for h in range(1, 7):
                y[i * seg:(i + 1) * seg] += env * np.sin(
                    2 * np.pi * f * h * t + rng.uniform(0, 0.3)) / (h * 3.0)
        # bass root, one octave below
        y[i * seg:(i + 1) * seg] += 0.5 * env * np.sin(2 * np.pi * (root / 2) * t)
    return _set_rms(y, -23.0)


# ---------------------------------------------------------------------------
# Environments. Each returns (noise_signal, target_rms_db, recipe_note)
# ---------------------------------------------------------------------------

def empty_room(rng):
    """Near-silence: faint pink room tone + 50 Hz mains hum."""
    x = _shaped_noise(rng, [(20, -6), (200, -14), (1000, -30), (8000, -52)])
    x += 0.02 * np.sin(2 * np.pi * 50 * T)
    return _set_rms(x, -62.0)


def busy_street(rng):
    """Traffic roar (LF-heavy) + 3 vehicle pass-bys + a distant horn."""
    x = _shaped_noise(rng, [(20, 0), (120, 2), (400, -4), (1000, -12), (4000, -26), (12000, -40)])
    for t0, dur, lvl in ((0.4, 1.6, 0.9), (2.2, 1.3, 0.7), (3.6, 1.8, 1.0)):
        n = int(dur * SR)
        env = np.sin(np.pi * np.arange(n) / n) ** 2
        car = _shaped_noise(rng, [(100, 2), (500, 0), (900, -6), (3000, -24)])[:n]
        x = _burst(x, t0, dur, car * env * lvl * 0.6)
    x = _burst(x, 1.15, 0.35, _tone_burst(392, 0.35, 0.05, decay=False))
    return _set_rms(x, -21.0)


def bus_interior(rng):
    """Diesel rumble + engine harmonic stack (AM roughness) + road hiss."""
    x = _shaped_noise(rng, [(20, 4), (150, 2), (400, -8), (1200, -20), (6000, -38)])
    eng = np.zeros(N)
    for h in range(1, 7):
        eng += np.sin(2 * np.pi * 55 * h * T) / h
    x += _am(eng, 11.0, 0.5) * 0.05
    x += _shaped_noise(rng, [(500, -20), (1500, -16), (5000, -30)]) * 0.3
    return _set_rms(x, -19.0)


def _rail_clacks(rng, x, every=0.92, level=0.5):
    t0 = 0.2
    while t0 < DURATION_S - 0.2:
        for dt in (0.0, 0.14):  # bogie double-clack
            x = _burst(x, t0 + dt, 0.05,
                       _decay_burst(rng, 0.05, [(300, -6), (1500, 0), (4000, -8)], level))
        t0 += every + rng.uniform(-0.05, 0.05)
    return x


from .model import DURATION_S  # noqa: E402  (used by _rail_clacks)


def train(rng):
    """Rolling rumble + rail hiss + jointed-rail clack pairs."""
    x = _shaped_noise(rng, [(20, 3), (200, 0), (600, -10), (2000, -18), (8000, -34)])
    x += _shaped_noise(rng, [(1000, -14), (3000, -10), (6000, -22)]) * 0.35
    x = _rail_clacks(rng, x)
    return _set_rms(x, -20.0)


def airplane_cabin(rng):
    """Broadband cabin roar peaking 250-500 Hz, near-constant level."""
    x = _shaped_noise(rng, [(20, -2), (120, 2), (350, 3), (800, -2), (2000, -10), (6000, -22), (14000, -36)])
    x = _am(x, 0.07, 0.06)  # very slow wander
    return _set_rms(x, -22.0)


def subway(rng):
    """Train recipe, louder LF, + two tunnel screech sweeps."""
    x = _shaped_noise(rng, [(20, 5), (150, 3), (500, -6), (1500, -16), (6000, -32)])
    x = _rail_clacks(rng, x, every=0.8, level=0.6)
    x = _burst(x, 1.3, 0.7, _tone_burst(2500, 0.7, 0.06, sweep_to=3400, decay=False))
    x = _burst(x, 3.4, 0.6, _tone_burst(3100, 0.6, 0.05, sweep_to=2600, decay=False))
    return _set_rms(x, -18.0)


def _babble(rng, voices=4, base_profile=None):
    """Speech-shaped babble: band-limited noise voices with syllabic AM."""
    y = np.zeros(N)
    for v in range(voices):
        fc = 450 + 220 * v + rng.uniform(-60, 60)
        prof = [(100, -30), (fc * 0.6, -6), (fc, 0), (fc * 1.8, -8), (4000, -26)]
        voice = _shaped_noise(rng, prof)
        # syllabic gating: random burst envelope at ~4 Hz
        gate = np.clip(rng.standard_normal(N // 512 + 2), -1, 2)
        gate = np.interp(np.arange(N), np.arange(len(gate)) * 512, gate)
        gate = 0.35 + 0.65 * (gate - gate.min()) / (gate.max() - gate.min() + 1e-9)
        y += voice * gate * (0.8 + 0.2 * np.sin(2 * np.pi * (3.5 + v * 0.4) * T))
    return y


def cafe_babble(rng):
    """Four-voice babble + cup clinks + room tone."""
    x = _babble(rng, voices=4)
    x += _shaped_noise(rng, [(100, -16), (800, -22), (6000, -36)]) * 0.4
    for t0 in rng.uniform(0.3, 4.6, 6):
        x = _burst(x, float(t0), 0.12, _tone_burst(rng.uniform(4200, 5600), 0.12, 0.05))
    return _set_rms(x, -26.0)


def open_plan_office(rng):
    """HVAC hum/roar + distant low babble + sparse typing."""
    x = _shaped_noise(rng, [(40, -4), (200, -8), (1000, -20), (6000, -36)])
    x += 0.015 * np.sin(2 * np.pi * 120 * T)
    x += _babble(rng, voices=3) * 0.25
    x = _typing(rng, x, clusters=3, level=0.25)
    return _set_rms(x, -34.0)


def wind(rng):
    """LF-heavy pink noise with slow, deep gust modulation."""
    x = _shaped_noise(rng, [(20, 4), (150, 2), (500, -8), (2000, -24), (8000, -44)])
    knots = np.arange(0, N, 2048)
    gust = np.interp(np.arange(N), knots, rng.standard_normal(len(knots)))
    gust = (gust - gust.min()) / (gust.max() - gust.min() + 1e-9)
    x *= 0.25 + 0.95 * gust ** 1.5
    return _set_rms(x, -24.0)


def rain(rng):
    """Steady broadband patter (HF-rich) + dense micro-impulses + faint rumble."""
    x = _shaped_noise(rng, [(200, -16), (600, -4), (2000, 0), (6000, -2), (14000, -10)])
    idx = rng.integers(0, N - 200, 2600)
    for i in idx:
        x[i:i + 60] += rng.uniform(0.05, 0.3) * np.exp(-np.arange(60) / 12.0)
    x += _shaped_noise(rng, [(30, -6), (150, -14), (600, -34)]) * 0.3
    return _set_rms(x, -28.0)


def construction(rng):
    """Rumble + hammering window + drill window + reversing beeper."""
    x = _shaped_noise(rng, [(25, 3), (180, 0), (600, -12), (2500, -26), (9000, -40)])
    t0 = 0.3  # hammering ~1.7 Hz for ~1.8 s
    while t0 < 2.1:
        x = _burst(x, t0, 0.1, _decay_burst(rng, 0.1, [(80, 2), (300, 0), (1200, -16)], 0.9))
        t0 += 0.59
    drill_t = np.arange(int(1.2 * SR)) / SR  # drill ~2.6-3.8 s
    drill = sum(np.sin(2 * np.pi * 180 * h * drill_t) / h for h in range(1, 5))
    drill *= 0.6 + 0.4 * np.sin(2 * np.pi * 25 * drill_t)
    x = _burst(x, 2.6, 1.2, drill * 0.12)
    for k in range(3):  # reversing beeper pulses
        x = _burst(x, 4.1 + k * 0.32, 0.18, _tone_burst(1050, 0.18, 0.05, decay=False))
    return _set_rms(x, -17.0)


def crowd_square(rng):
    """Distant low-passed babble + footstep thumps + open-air tone."""
    x = _babble(rng, voices=5)
    X = np.fft.rfft(x)
    freqs = np.fft.rfftfreq(N, 1.0 / SR)
    x = np.fft.irfft(X * 10.0 ** (interp_curve_db(freqs, [(300, 2), (900, 0), (2000, -14), (5000, -34)]) / 20.0), N)
    x += _shaped_noise(rng, [(60, -8), (400, -14), (3000, -30)]) * 0.4
    t0 = 0.4
    while t0 < DURATION_S - 0.3:
        x = _burst(x, t0, 0.07, _decay_burst(rng, 0.07, [(60, 2), (180, 0), (500, -18)], 0.35))
        t0 += rng.uniform(0.45, 0.8)
    return _set_rms(x, -27.0)


def home_tv(rng):
    """TV speech (speech-shaped, programme dynamics) + room tone."""
    x = _babble(rng, voices=1)
    knots = np.arange(0, N, SR // 2)
    dyn = np.interp(np.arange(N), knots, rng.uniform(0.45, 1.0, len(knots)))
    x = x * dyn
    x += _shaped_noise(rng, [(80, -14), (500, -20), (4000, -34)]) * 0.5
    return _set_rms(x, -30.0)


def _typing(rng, x, clusters=6, level=0.6):
    for _ in range(clusters):
        t0 = rng.uniform(0.2, DURATION_S - 0.8)
        for _ in range(rng.integers(4, 10)):
            x = _burst(x, t0, 0.012,
                       _decay_burst(rng, 0.012, [(1500, -10), (3200, 0), (6000, -6)], level))
            t0 += rng.uniform(0.07, 0.19)
    return x


def keyboard_office(rng):
    """Quiet room + typing clusters + isolated mouse clicks."""
    x = _shaped_noise(rng, [(60, -12), (400, -18), (3000, -32)])
    x = _typing(rng, x, clusters=6, level=0.7)
    for t0 in rng.uniform(0.5, 4.5, 5):
        x = _burst(x, float(t0), 0.006,
                   _decay_burst(rng, 0.006, [(2000, -6), (4500, 0), (8000, -8)], 0.8))
    return _set_rms(x, -38.0)


def baby_crying(rng):
    """Crude cry model: harmonic stack ~520 Hz with vibrato, cry/inhale cycles."""
    y = np.zeros(N)
    t0 = 0.2
    while t0 < DURATION_S - 1.0:
        dur = rng.uniform(0.7, 1.1)
        n = int(dur * SR)
        t = np.arange(n) / SR
        f0 = 520 * (1 + 0.03 * np.sin(2 * np.pi * 5.5 * t))
        ph = 2 * np.pi * np.cumsum(f0) / SR
        env = np.minimum(1.0, t / 0.08) * (0.75 + 0.25 * np.sin(2 * np.pi * 9 * t))
        cry = sum(np.sin(ph * h) / (h ** 1.2) for h in range(1, 5))
        y = _burst(y, t0, dur, cry * env * 0.5)
        y = _burst(y, t0 + dur + 0.05, 0.18,
                   _decay_burst(rng, 0.18, [(800, -8), (2500, 0), (6000, -14)], 0.15))
        t0 += dur + rng.uniform(0.3, 0.55)
    return _set_rms(y, -16.0)


ENVIRONMENTS = [
    # (name, seed, fn, target_rms_db, transit_like)
    ("empty_room",       101, empty_room,       -62.0, False),
    ("keyboard_office",  102, keyboard_office,  -38.0, False),
    ("open_plan_office", 103, open_plan_office, -34.0, False),
    ("home_tv",          104, home_tv,          -30.0, False),
    ("rain",             105, rain,             -28.0, False),
    ("crowd_square",     106, crowd_square,     -27.0, False),
    ("cafe_babble",      107, cafe_babble,      -26.0, False),
    ("wind",             108, wind,             -24.0, False),
    ("airplane_cabin",   109, airplane_cabin,   -22.0, True),
    ("busy_street",      110, busy_street,      -21.0, True),
    ("train",            111, train,            -20.0, True),
    ("bus_interior",     112, bus_interior,     -19.0, True),
    ("subway",           113, subway,           -18.0, True),
    ("construction",     114, construction,     -17.0, False),
    ("baby_crying",      115, baby_crying,      -16.0, False),
]
