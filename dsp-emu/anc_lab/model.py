"""Signal-chain model: curves, filtering, levels, safety caps, WAV I/O.

All processing is frequency-domain magnitude shaping (zero-phase). That
is a deliberate model simplification: it makes band metrics exact and
the lab deterministic, at the cost of not modelling phase/group delay.
"""
import math
import wave

import numpy as np
from scipy.io import wavfile

SR = 48000
DURATION_S = 5.0
N = int(SR * DURATION_S)

# ---------------------------------------------------------------------------
# SAFETY CAPS (standing rule from the maintainer)
#
# Unbounded ANC/driver gains are a real hardware-damage vector: a DSP that
# boosts without limit can overdrive the driver (overexcursion, voice-coil
# heating) and, in an ANC loop, can pump energy into the ear. These caps
# exist so that no model variant - and later, no firmware change prototyped
# in this lab - can produce an unsafe output:
#
# * MAX_BAND_BOOST_DB: no variant may boost ANY frequency band of ANY path
#   by more than this. ANC curves are attenuation-only (<= 0 dB) by
#   construction; the PEQ improvement is the only boosting path and is
#   clamped to this cap.
# * OUTPUT_CEILING_DBFS: rendered mixes are gain-staged so the peak never
#   exceeds this. Sustained output above 0 dBFS is impossible by
#   construction after staging, and the suite asserts it (plus zero
#   clipped samples in the int16 render).
# ---------------------------------------------------------------------------
MAX_BAND_BOOST_DB = 3.0
MAX_BAND_CUT_DB = -24.0
OUTPUT_CEILING_DBFS = -0.3

OCTAVE_CENTERS = [63, 125, 250, 500, 1000, 2000, 4000, 8000]

# ANC magnitude-response model curves: (freq Hz, attenuation dB).
# Attenuation-only (all values <= 0). Shape rationale: hybrid
# feedforward+feedback ANC cancels best in the low-mid band; performance
# rolls off above ~1-2 kHz where wavelength vs. mic/driver geometry and
# loop delay dominate, and at the very bottom where driver excursion
# limits anti-noise level.
ANC_MODEL_CURVE = [
    (20, -2.0), (50, -10.0), (100, -18.0), (200, -23.0), (400, -21.0),
    (800, -15.0), (1600, -9.0), (3200, -4.0), (6400, -1.0), (12800, 0.0),
]
# Improvement variant A: deeper low-frequency cancellation - the target a
# better-tuned FF/FB loop (more LF loop gain, still excursion-limited)
# would aim at. Still attenuation-only.
DEEP_LF_CURVE = [
    (20, -6.0), (50, -18.0), (100, -27.0), (200, -30.0), (400, -24.0),
    (800, -16.0), (1600, -9.0), (3200, -4.0), (6400, -1.0), (12800, 0.0),
]
# Improvement variant B: ANC model + a complementary PEQ preset on the
# music path (gentle bass lift + presence, of the kind used to restore
# perceived body when ANC changes ear coupling). Clamped to the safety
# cap below - this is the only curve allowed to boost, and only to
# +MAX_BAND_BOOST_DB.
PEQ_PRESET_CURVE = [
    (20, 1.0), (60, 2.0), (120, 2.0), (250, 0.5), (500, 0.0),
    (1000, 0.5), (2000, 1.5), (3200, 3.0), (5000, 2.0), (8000, -1.0),
    (14000, -1.0),
]


def clamp_peq(curve):
    return [(f, min(max(db, MAX_BAND_CUT_DB), MAX_BAND_BOOST_DB))
            for f, db in curve]


PEQ_PRESET_CURVE = clamp_peq(PEQ_PRESET_CURVE)


def interp_curve_db(freqs, points):
    """Interpolate a (freq, dB) curve at `freqs`, linear in log-freq.
    Outside the point range the end values are held."""
    pf = np.array([p[0] for p in points], dtype=float)
    pdb = np.array([p[1] for p in points], dtype=float)
    lf = np.log10(np.maximum(freqs, 1.0))
    return np.interp(lf, np.log10(pf), pdb)


def apply_curve_db(x, sr, points):
    """Apply a magnitude curve (dB) to signal x in the frequency domain."""
    X = np.fft.rfft(x)
    freqs = np.fft.rfftfreq(len(x), 1.0 / sr)
    gain = 10.0 ** (interp_curve_db(freqs, points) / 20.0)
    return np.fft.irfft(X * gain, len(x))


def a_weight_db(freqs):
    """IEC A-weighting (dB) at the given frequencies."""
    f = np.maximum(freqs, 1.0)
    f2 = f * f
    ra = (12194.0 ** 2 * f2 * f2) / (
        (f2 + 20.6 ** 2) * np.sqrt((f2 + 107.7 ** 2) * (f2 + 737.9 ** 2))
        * (f2 + 12194.0 ** 2))
    return 20.0 * np.log10(np.maximum(ra, 1e-12)) + 2.00


def a_weighted_level_db(x, sr):
    """A-weighted RMS level of x in dBFS (frequency-domain weighting)."""
    X = np.fft.rfft(x)
    freqs = np.fft.rfftfreq(len(x), 1.0 / sr)
    w = 10.0 ** (a_weight_db(freqs) / 20.0)
    # Parseval-consistent weighted power
    power = np.sum((np.abs(X) * w) ** 2) / (len(x) ** 2) * 2.0
    return 10.0 * math.log10(max(power, 1e-20))


def rms_db(x):
    return 20.0 * math.log10(max(float(np.sqrt(np.mean(x ** 2))), 1e-12))


def band_levels_db(x, sr):
    """Per-octave-band RMS levels (dBFS) via frequency-domain masks."""
    X = np.fft.rfft(x)
    freqs = np.fft.rfftfreq(len(x), 1.0 / sr)
    out = {}
    for fc in OCTAVE_CENTERS:
        lo, hi = fc / math.sqrt(2.0), fc * math.sqrt(2.0)
        mask = (freqs >= lo) & (freqs < hi)
        power = np.sum(np.abs(X[mask]) ** 2) / (len(x) ** 2) * 2.0
        out[fc] = 10.0 * math.log10(max(power, 1e-20))
    return out


def gain_stage(x, ceiling_dbfs=OUTPUT_CEILING_DBFS):
    """Scale x down (never up) so its peak <= ceiling. Returns (y, gain_db)."""
    peak = float(np.max(np.abs(x))) if len(x) else 0.0
    ceiling = 10.0 ** (ceiling_dbfs / 20.0)
    if peak <= ceiling or peak == 0.0:
        return x.astype(np.float64), 0.0
    g = ceiling / peak
    return x * g, 20.0 * math.log10(g)


def write_wav16(path, x):
    """Write float signal as 16-bit PCM WAV. Caller must gain-stage first;
    this asserts the no-clip contract instead of silently clipping."""
    peak = float(np.max(np.abs(x))) if len(x) else 0.0
    assert peak <= 1.0, f"write_wav16: peak {peak} > 1.0 would clip"
    pcm = np.round(x * 32767.0).astype(np.int16)
    assert not np.any(np.abs(pcm.astype(np.int32)) >= 32767), \
        "write_wav16: sample at full scale (clipping)"
    wavfile.write(path, SR, pcm)
    return peak
