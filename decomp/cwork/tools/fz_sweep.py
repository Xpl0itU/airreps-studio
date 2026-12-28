#!/usr/bin/env python3
"""fz_sweep — Task FZ regression sweep: the joint-steering
extension must only ADD cases. Sample of already-promoted
records (all 12 Task FT promotions, every 50th Task FX
promotion, every 6th Task FY promotion) re-adjudicated
TWICE under each record's origin-tranche configuration —
once with JOINT_STEERING off (the chain as it stood) and
once with it on (the extended chain). The property
checked per record, explicitly:
  * every non-joint case of the extended run has the
    SAME status as the corresponding case of the
    baseline run (case-name keyed);
  * the record promotes under both runs;
  * no joint case fails.
Any violation is reported per record, not averaged away.
Checkpointed to fz-sweep-raw.json. Run with the
decomp-tools venv python; TMPDIR must be the workspace."""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band as gb  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ft = _load("ft_formed", "ft_formed.py")
MD = ft.MD

FW_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
            "-fno-delete-null-pointer-checks"]
FY_ENTRY_LR = ["0x0824274c", "0x0833ef0c", "0x0833f2ac",
               "0x08346f84", "0x08347138", "0x083472a4",
               "0x08362428"]

CONFIGS = {
    # FT ran before the FW fixes existed: plain build.
    "ft": {"flags": [], "prefix": False, "link": False,
           "rel": False, "apsr": None},
    "fx": {"flags": FW_FLAGS, "prefix": True, "link": True,
           "rel": False, "apsr": None},
    "fy": {"flags": FW_FLAGS, "prefix": True, "link": True,
           "rel": True, "apsr": 0},
}


def sample():
    out = []
    for grp, fn, step in (("ft", "adjudication-ft.json", 1),
                          ("fx", "adjudication-fx.json", 50),
                          ("fy", "adjudication-fy.json", 6)):
        d = json.loads((HERE.parent / fn).read_text())
        prom = sorted(a for a, e in d.items()
                      if e["verdict"].startswith("PROMOTE"))
        for a in prom[::step]:
            out.append((grp, a, d[a]))
    return out


def apply_cfg(grp):
    c = CONFIGS[grp]
    ft.BUILD_EXTRA_FLAGS = list(c["flags"])
    ft.PREFIX_MOD4_2 = c["prefix"]
    ft.VMA_LINK = c["link"]
    ft.FRAME_RELATIVIZE = c["rel"]
    ft.ENTRY_APSR = c["apsr"]
    gb.ENTRY_REGS.clear()
    if grp == "fy":
        gb.ENTRY_REGS.update(int(a, 16) for a in FY_ENTRY_LR)


def promotes(rec):
    return ("error" not in rec and not rec["fail_detail"]
            and rec["comparable"] >= 4
            and rec["blocks_covered"] == rec["blocks_total"])


def main():
    outp = HERE.parent / "fz-sweep-raw.json"
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    todo = sample()
    for grp, addr_s, prior0 in todo:
        if addr_s in raw:
            continue
        prior = dict(prior0)
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        apply_cfg(grp)
        try:
            ft.JOINT_STEERING = False
            base = ft.adjudicate(addr_s, prior, img, MD)
            ft.JOINT_STEERING = True
            ext = ft.adjudicate(addr_s, prior, img, MD)
            bstat = {c["case"]: c["status"]
                     for c in base["cases"]}
            estat = {c["case"]: c["status"]
                     for c in ext["cases"] if not c.get("joint")}
            diffs = {k: (bstat.get(k), estat.get(k))
                     for k in set(bstat) | set(estat)
                     if bstat.get(k) != estat.get(k)}
            joint_fails = [c["case"] for c in ext["cases"]
                           if c.get("joint")
                           and c["status"] == "fail"]
            raw[addr_s] = {
                "group": grp,
                "base_promotes": promotes(base),
                "ext_promotes": promotes(ext),
                "case_status_diffs": {
                    k: list(v) for k, v in diffs.items()},
                "joint_cases": sum(1 for c in ext["cases"]
                                   if c.get("joint")),
                "joint_fails": joint_fails,
                "ok": promotes(base) and promotes(ext)
                and not diffs and not joint_fails}
        except Exception as e:
            raw[addr_s] = {"group": grp,
                           "error": f"{type(e).__name__}: {e}",
                           "ok": False}
        r = raw[addr_s]
        print(f"{addr_s} [{grp}]: ok={r['ok']} "
              f"diffs={len(r.get('case_status_diffs', {}))} "
              f"joint={r.get('joint_cases')}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    bad = {a: r for a, r in raw.items() if not r["ok"]}
    print(f"sweep: {len(raw)} records, {len(bad)} violations")
    (HERE.parent / "fz-sweep.json").write_text(json.dumps(
        {"records": len(raw), "violations": bad}, indent=1))


if __name__ == "__main__":
    main()
