"""Transient test cases for the ANC lab: impulses, clicks, door slams,
keyboard strikes — the sounds whose leading edge physically leaks past
ANC because the anti-noise cannot be computed before the chain's own
latency elapses (emulator/docs/timing-model.md §7.3).

MODEL FIDELITY — same labelling discipline as the rest of the lab:
this is not firmware execution. The residual is computed with a
first-order causal latency model: the chain emits anti-noise
anti(t) = -c * x(t - L), where L is the end-to-end chain latency
(frame period + modelled ADC/DAC delay) and c is the steady-state
cancellation coefficient (c = 0.9, i.e. ~20 dB steady cancellation,
in line with the anc_model curve's mid-band depth). Consequences the
assertions pin down:
  * in the first L after an onset, x(t-L) does not yet contain the
    transient, so the residual equals the input: the leak is ~0 dB;
  * after L, cancellation engages and the leak falls;
  * larger frame size -> larger L -> more leaked energy in any fixed
    window. This is the trade-off the emulator's deadline accounting
    exists to judge optimisations against (Phase 2 repeats these
    measurements at firmware fidelity via emulator/audioBridge.ts).
"""
import numpy as np

from .model import SR

# Modelled fixed converter delay (ADC + DAC), seconds. A test
# parameter, NOT a firmware constant (timing-model §7.1: UNKNOWN).
CONVERTER_DELAY_S = 100e-6
CANCEL_COEFF = 0.9


def _burst_at(x, onset_s, sig):
    n0 = int(onset_s * SR)
    n = min(len(sig), len(x) - n0)
    x[n0:n0 + n] += sig[:n]
    return x


def _decay_burst(rng, dur_s, freq, level=0.7, decay_s=0.004):
    n = int(dur_s * SR)
    t = np.arange(n) / SR
    env = np.exp(-t / decay_s)
    ph = 2 * np.pi * freq * t
    return level * env * np.sin(ph) * rng.choice([-1.0, 1.0])


def impulse(seed=201):
    """Single snap (hand-clap-like): 3 ms broadband decay burst."""
    rng = np.random.default_rng(seed)
    x = np.zeros(SR)
    n = int(0.003 * SR)
    t = np.arange(n) / SR
    sig = 0.8 * np.exp(-t / 0.0008) * rng.standard_normal(n)
    return _burst_at(x, 0.25, sig), [0.25]


def click_train(seed=202):
    """Clicks every 50 ms — later clicks test the converged chain."""
    rng = np.random.default_rng(seed)
    x = np.zeros(SR)
    onsets = [0.1 + 0.05 * k for k in range(12)]
    for o in onsets:
        x = _burst_at(x, o, _decay_burst(rng, 0.004, 3000, 0.6, 0.0012))
    return x, onsets


def door_slam(seed=203):
    """Latch click + 90 Hz thump with a 250 ms decay."""
    rng = np.random.default_rng(seed)
    x = np.zeros(SR)
    x = _burst_at(x, 0.3, _decay_burst(rng, 0.004, 4500, 0.5, 0.001))
    n = int(0.25 * SR)
    t = np.arange(n) / SR
    thump = 0.85 * np.exp(-t / 0.06) * np.sin(2 * np.pi * 90 * t)
    return _burst_at(x, 0.3, thump), [0.3]


def keyboard_strikes(seed=204):
    """Isolated key strikes: short 2-6 kHz decay bursts, irregular gaps."""
    rng = np.random.default_rng(seed)
    x = np.zeros(SR)
    onsets = [0.15, 0.42, 0.9, 1.35]
    for o in onsets:
        f = float(rng.uniform(2000, 6000))
        x = _burst_at(x, o, _decay_burst(rng, 0.012, f, 0.65, 0.003))
    return x, onsets


CASES = [
    ("impulse", impulse),
    ("click_train", click_train),
    ("door_slam", door_slam),
    ("keyboard_strikes", keyboard_strikes),
]


def latency_samples(frame_size, converter_delay_s=CONVERTER_DELAY_S):
    """End-to-end latency L in samples: one frame period + converters."""
    return int(round(frame_size + converter_delay_s * SR))


def residual_with_latency(x, frame_size, coeff=CANCEL_COEFF):
    """residual(t) = x(t) - coeff * x(t - L)."""
    L = latency_samples(frame_size)
    anti = np.zeros_like(x)
    if L < len(x):
        anti[L:] = coeff * x[:-L] if L > 0 else coeff * x
    return x - anti


def leak_db(x, residual, onset_s, window_s):
    """Residual/input energy ratio (dB) in [onset, onset+window)."""
    n0 = int(onset_s * SR)
    n1 = min(len(x), n0 + int(window_s * SR))
    ein = float(np.sum(x[n0:n1] ** 2))
    eout = float(np.sum(residual[n0:n1] ** 2))
    if ein <= 0:
        return 0.0
    return 10.0 * np.log10(max(eout, 1e-20) / ein)


def run_transient_checks(record):
    """Run the transient assertions, reporting through `record` (the
    run_all assertion sink). Returns a results dict for results.json."""
    out = {}
    for name, gen in CASES:
        x, onsets = gen()
        res32 = residual_with_latency(x, frame_size=32)
        leak1 = float(np.mean([leak_db(x, res32, o, 0.001) for o in onsets]))
        leak20 = float(np.mean([leak_db(x, res32, o, 0.020) for o in onsets]))
        out[name] = {"leak_0_1ms_db": round(leak1, 2),
                     "leak_0_20ms_db": round(leak20, 2),
                     "latency_ms_frame32": round(latency_samples(32) / SR * 1000, 3)}
        # T1: the leading edge leaks essentially unattenuated.
        record("T1", f"{name}: leak in first 1 ms {leak1:+.2f} dB >= -1 dB "
                     f"(leading edge precedes the chain)", leak1 >= -1.0)
        # T2: once the latency elapses, cancellation engages.
        record("T2", f"{name}: leak over 20 ms {leak20:+.2f} dB at least 6 dB "
                     f"below the 1 ms leak", leak20 <= leak1 - 6.0)
    # T3: frame size trades directly against leaked energy.
    x, onsets = click_train()
    leak16 = float(np.mean([leak_db(x, residual_with_latency(x, 16), o, 0.005)
                            for o in onsets]))
    leak64 = float(np.mean([leak_db(x, residual_with_latency(x, 64), o, 0.005)
                            for o in onsets]))
    out["frame_size_sweep"] = {"leak_0_5ms_frame16_db": round(leak16, 2),
                               "leak_0_5ms_frame64_db": round(leak64, 2)}
    record("T3", f"click_train: 0-5 ms leak grows with frame size "
                 f"(16: {leak16:+.2f} dB, 64: {leak64:+.2f} dB)",
           leak64 >= leak16 + 1.0)
    # T4: despite the leaks, the chain still reduces overall energy.
    res = residual_with_latency(x, 32)
    overall = 10.0 * np.log10(float(np.sum(res ** 2)) / float(np.sum(x ** 2)))
    out["click_train_overall_db"] = round(overall, 2)
    record("T4", f"click_train: overall residual {overall:+.2f} dB <= -6 dB "
                 f"(leaks are brief, cancellation dominates)",
           overall <= -6.0)
    return out
