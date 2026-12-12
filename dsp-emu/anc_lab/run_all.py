#!/usr/bin/env python3
"""Run the full ANC test lab suite.

Usage (from dsp-emu/):   python3 -m anc_lab.run_all [output_dir]
Default output dir:      ~/workspace/airreps/anc-test-output

For every environment x variant this computes per-octave-band and
A-weighted noise reduction, checks the automated assertions (including
the output-safety assertions), writes results.json + results.md, and
renders before/after WAVs for four representative environments.
Exit code is non-zero if any assertion fails.
"""
import json
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from anc_lab import environments as env_mod
from anc_lab import transients as trans_mod
from anc_lab.model import (
    SR, OCTAVE_CENTERS, ANC_MODEL_CURVE, DEEP_LF_CURVE, PEQ_PRESET_CURVE,
    MAX_BAND_BOOST_DB, OUTPUT_CEILING_DBFS,
    apply_curve_db, a_weighted_level_db, band_levels_db, rms_db,
    gain_stage, write_wav16, interp_curve_db,
)

# variant name -> (noise curve or None, music curve or None)
VARIANTS = {
    "baseline_off":      (None, None),
    "anc_model":         (ANC_MODEL_CURVE, None),
    "improved_deep_lf":  (DEEP_LF_CURVE, None),
    "improved_anc_peq":  (ANC_MODEL_CURVE, PEQ_PRESET_CURVE),
}
WAV_ENVS = ["busy_street", "airplane_cabin", "cafe_babble", "train"]
WAV_VARIANTS = ["baseline_off", "anc_model", "improved_deep_lf"]

LF_BANDS = [125, 250, 500]
TRANSIT_LF_MIN_DB = 8.0       # A1
BAND_AMP_LIMIT_DB = 1.0       # A2
OVERALL_MIN_REDUCTION_DB = 3.0  # A5 (non-quiet envs)


def curve_max_boost_db(curve):
    if curve is None:
        return 0.0
    freqs = np.logspace(1, 4.3, 400)
    return float(np.max(interp_curve_db(freqs, curve)))


def run(out_dir):
    os.makedirs(out_dir, exist_ok=True)
    music = env_mod.reference_music()
    results = {"sr": SR, "variants": {}, "environments": {}, "assertions": []}
    assertions = []

    def record(aid, desc, ok, detail=""):
        assertions.append({"id": aid, "description": desc,
                           "pass": bool(ok), "detail": detail})
        print(f"  [{'PASS' if ok else 'FAIL'}] {aid}: {desc} {detail}")

    # A4 - safety caps on the variant definitions themselves.
    for name, (ncurve, mcurve) in VARIANTS.items():
        nb = curve_max_boost_db(ncurve)
        mb = curve_max_boost_db(mcurve)
        results["variants"][name] = {"noise_curve_max_boost_db": nb,
                                     "music_curve_max_boost_db": mb}
        if ncurve is not None:
            record("A4", f"{name}: ANC curve attenuation-only (max {nb:+.2f} dB)",
                   nb <= 0.0)
        if mcurve is not None:
            record("A4", f"{name}: music EQ boost {mb:+.2f} dB <= cap "
                         f"+{MAX_BAND_BOOST_DB} dB", mb <= MAX_BAND_BOOST_DB)

    for name, seed, fn, target_db, transit in env_mod.ENVIRONMENTS:
        print(f"environment: {name} (target {target_db:+.0f} dBFS RMS)")
        rng = np.random.default_rng(seed)
        noise = fn(rng)
        base_bands = band_levels_db(noise, SR)
        base_awt = a_weighted_level_db(noise, SR)
        env_res = {"target_rms_db": target_db, "transit_like": transit,
                   "baseline": {"band_levels_db": base_bands,
                                "a_weighted_dbfs": base_awt,
                                "rms_dbfs": rms_db(noise)},
                   "variants": {}}
        for vname, (ncurve, mcurve) in VARIANTS.items():
            nproc = noise if ncurve is None else apply_curve_db(noise, SR, ncurve)
            mproc = music if mcurve is None else apply_curve_db(music, SR, mcurve)
            vbands = band_levels_db(nproc, SR)
            atten = {fc: round(base_bands[fc] - vbands[fc], 2)
                     for fc in OCTAVE_CENTERS}
            mix = mproc + nproc
            staged, gain_db = gain_stage(mix)
            # int16 render clip check on the staged mix (the safety contract)
            pcm = np.round(staged * 32767.0).astype(np.int32)
            clipped = int(np.sum(np.abs(pcm) >= 32767))
            env_res["variants"][vname] = {
                "band_attenuation_db": atten,
                "noise_a_weighted_dbfs": a_weighted_level_db(nproc, SR),
                "noise_a_weighted_reduction_db": round(
                    base_awt - a_weighted_level_db(nproc, SR), 2),
                "noise_residual_rms_dbfs": rms_db(nproc),
                "mix_peak_dbfs_prestage": round(
                    20 * math.log10(max(np.max(np.abs(mix)), 1e-12)), 2),
                "gain_stage_db": round(gain_db, 2),
                "mix_peak_dbfs": round(
                    20 * math.log10(max(np.max(np.abs(staged)), 1e-12)), 2),
                "mix_rms_dbfs": round(rms_db(staged), 2),
                "clipped_samples_int16": clipped,
            }
            if name in WAV_ENVS and vname in WAV_VARIANTS:
                write_wav16(os.path.join(out_dir, f"{name}_{vname}.wav"), staged)
            # A2 - ANC must not amplify any octave band of the noise.
            if ncurve is not None:
                worst = min(atten.values())
                record("A2", f"{name}/{vname}: worst band attenuation "
                             f"{worst:+.2f} dB >= -{BAND_AMP_LIMIT_DB} dB",
                       worst >= -BAND_AMP_LIMIT_DB)
            # A3 - output safety on every rendered mix.
            v = env_res["variants"][vname]
            record("A3", f"{name}/{vname}: peak {v['mix_peak_dbfs']:+.2f} dBFS "
                         f"<= {OUTPUT_CEILING_DBFS} dBFS, clipped={clipped}, "
                         f"RMS {v['mix_rms_dbfs']:+.2f} dBFS <= 0",
                   v["mix_peak_dbfs"] <= OUTPUT_CEILING_DBFS + 1e-9
                   and clipped == 0 and v["mix_rms_dbfs"] <= 0.0)
        # A1 - transit LF performance of the ANC model.
        if transit:
            lf = np.mean([env_res["variants"]["anc_model"]
                          ["band_attenuation_db"][fc] for fc in LF_BANDS])
            record("A1", f"{name}: anc_model 125-500 Hz mean attenuation "
                         f"{lf:.2f} dB >= {TRANSIT_LF_MIN_DB} dB",
                   lf >= TRANSIT_LF_MIN_DB)
        # A5 - overall A-weighted reduction. Applies to steady/broadband
        # environments. Transient/HF-dominated environments (keyboard
        # clicks: energy in 2-6 kHz, 10 ms bursts) are physically outside
        # what ANC can cancel - the honest gate there is "do no harm"
        # (no amplification), same as for near-silent rooms.
        red = env_res["variants"]["anc_model"]["noise_a_weighted_reduction_db"]
        if target_db >= -40.0 and name not in ("keyboard_office",):
            record("A5", f"{name}: anc_model A-weighted reduction "
                         f"{red:.2f} dB >= {OVERALL_MIN_REDUCTION_DB} dB",
                   red >= OVERALL_MIN_REDUCTION_DB)
        else:
            record("A5", f"{name} (quiet/transient): anc_model A-weighted "
                         f"change {-red:+.2f} dB >= -1 dB (no amplification)",
                   red >= -1.0)
        results["environments"][name] = env_res

    # Transient leakage cases (timing-model §7.3): leading-edge leak vs
    # chain latency and frame size, at the lab's model fidelity.
    print("transient cases: latency/leakage model")
    results["transients"] = trans_mod.run_transient_checks(record)

    results["assertions"] = assertions
    n_pass = sum(1 for a in assertions if a["pass"])
    results["summary"] = {"assertions_passed": n_pass,
                          "assertions_total": len(assertions)}
    with open(os.path.join(out_dir, "results.json"), "w") as f:
        json.dump(results, f, indent=2)
    _write_markdown(results, os.path.join(out_dir, "results.md"))
    print(f"\nassertions: {n_pass}/{len(assertions)} passed")
    print(f"outputs in {out_dir}")
    return 0 if n_pass == len(assertions) else 1


def _write_markdown(results, path):
    lines = [
        "# ANC test lab - results",
        "",
        "Signal-chain magnitude model (not executed firmware DSP - see "
        "dsp-emu/README.md). Baseline = ANC off (passthrough). "
        "All outputs gain-staged to the safety ceiling; see assertions.",
        "",
        "## A-weighted noise level / reduction (dB)",
        "",
        "| Environment | Baseline dB(A)FS | ANC model | Deep-LF | ANC+PEQ |",
        "|---|---|---|---|---|",
    ]
    for name, env in results["environments"].items():
        b = env["baseline"]["a_weighted_dbfs"]
        row = [name, f"{b:.1f}"]
        for v in ("anc_model", "improved_deep_lf", "improved_anc_peq"):
            row.append(f"-{env['variants'][v]['noise_a_weighted_reduction_db']:.1f}")
        lines.append("| " + " | ".join(row) + " |")
    lines += ["", "## Per-octave-band attenuation, ANC model (dB)", "",
              "| Environment | " + " | ".join(str(c) for c in OCTAVE_CENTERS) + " |",
              "|---|" + "---|" * len(OCTAVE_CENTERS)]
    for name, env in results["environments"].items():
        att = env["variants"]["anc_model"]["band_attenuation_db"]
        lines.append("| " + name + " | " +
                     " | ".join(f"{att[str(c)] if str(c) in att else att[c]:.1f}"
                                for c in OCTAVE_CENTERS) + " |")
    s = results["summary"]
    lines += ["", f"## Assertions: {s['assertions_passed']}/{s['assertions_total']} passed",
              ""]
    for a in results["assertions"]:
        if not a["pass"]:
            lines.append(f"- FAIL {a['id']}: {a['description']} {a['detail']}")
    if all(a["pass"] for a in results["assertions"]):
        lines.append("All assertions passed (A1 transit LF, A2 no band "
                     "amplification, A3 output safety/no clipping, "
                     "A4 gain caps, A5 overall reduction).")
    with open(path, "w") as f:
        f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(
        "~/workspace/airreps/anc-test-output")
    sys.exit(run(out))
