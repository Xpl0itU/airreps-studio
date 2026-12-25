#!/usr/bin/env python3
"""gv_admit — admission gate for a candidate ae2run binary
(Task GV). A binary is admitted for adjudication on this
host only if, forced fresh:
  1. mini-parity: GL parity sample (2 records per class,
     8 records, 128 cases) — daemon verdict + detail equal
     the Python ground truth on every record;
  2. GM fail probe (tools/gm/formed_failprobe.py): every
     comparison MATCH (36 comparisons on the standard
     sample), exercising the compare's fail branches.
Exit 0 = admitted, 2 = rejected (reason on stderr).
Run by ae2run_host.admit(); also runnable by hand:
  python3 gv_admit.py <path-to-ae2run-binary>
"""
import io
import json
import os
import sys
from contextlib import redirect_stdout
from pathlib import Path

# The fail probe's Python side is ft_formed.run_case, which
# must take the Python path: declare ground-truth mode
# before any chain module is imported. AE2RUN_HOST_OFF
# keeps the daemon resolver out of the way — this gate
# spawns the candidate binary directly.
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ["AE2RUN_HOST_OFF"] = "1"

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools" / "gm"))

CANDIDATE = Path(sys.argv[1]).resolve()


def fail(msg):
    print(f"gv_admit: REJECTED {CANDIDATE}: {msg}",
          file=sys.stderr)
    sys.exit(2)


def main():
    if not CANDIDATE.exists():
        fail("binary missing")
    try:
        return _gate()
    except SystemExit:
        raise
    except Exception as e:
        fail(f"candidate errored in the gate: {e!r}")


def _gate():
    import ae2run_client
    ae2run_client.BIN = CANDIDATE
    # 1. mini-parity (verdict + detail, 128 cases/record)
    import parity as P
    import ae2_probe as ae2
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(2)
    if len(sample) < 4:
        fail(f"parity sample too small ({len(sample)})")
    for rec in sample:
        addr = int(rec["address"], 16)
        orig, cand, rv, fp = P.build_cand(rec, md)
        py = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                    returns_value=rv, observe_s0=fp)
        rs = ae2run_client.semantic_check_vma_rs(
            orig, cand, addr, cases=128, returns_value=rv,
            observe_s0=fp)
        if py != rs:
            fail(f"parity mismatch at {rec['address']}: "
                 f"py={py} rs={rs}")
        print(f"parity {rec['address']} ok", flush=True)

    # 2. fail probe (in-process; its summary JSON is the
    # last block on its stdout)
    import formed_failprobe as ff
    buf = io.StringIO()
    with redirect_stdout(buf):
        ff.main()
    out = buf.getvalue()
    summary = json.loads(out[out.rindex("\n{") + 1:])
    if summary["mismatches"] != 0 or summary["comparisons"] == 0:
        fail(f"fail probe: {summary['mismatches']} mismatches "
             f"of {summary['comparisons']}")
    print(f"fail probe ok: {summary['comparisons']} comparisons, "
          f"0 mismatches")
    print(f"gv_admit: ADMITTED {CANDIDATE}")


if __name__ == "__main__":
    main()
