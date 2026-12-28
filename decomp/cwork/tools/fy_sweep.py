#!/usr/bin/env python3
"""fy_sweep — Task FY regression sweep for the FY hooks:
  (1) verdict refresh: all 12 Task FT promotions + every
      50th Task FX promotion re-adjudicated under the FY
      machinery (FW build fixes + FRAME_RELATIVIZE +
      ENTRY_APSR=0). These are the formed-chain promotions
      whose compare path the hooks touch; every one must
      still promote. (FQ/FR/FS promotions ran on the std
      chain, whose compare path the FY hooks do not touch:
      ft_formed.run_case is formed-chain only, and the
      ae2._run_vma entry_apsr kwarg defaults to None.)
  (2) ae2 control: _run_vma called without entry_apsr vs
      with entry_apsr=None on one record/case must return
      identical results (the kwarg is inert by default).
  (3) ENTRY_REGS control: rendering a non-declared record
      with the FY declared set populated vs empty must
      produce byte-identical source (the declaration is
      consulted by address only).
Checkpointed to fy-sweep.json.
Run with the decomp-tools venv python."""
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


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")
fyd2 = _load("fy_diag2", "fy_diag2.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0

FLASH = cprobe.FLASH_OF_RAW0
ENTRY_LR = [0x0824274c, 0x0833ef0c, 0x0833f2ac, 0x08346f84,
            0x08347138, 0x083472a4, 0x08362428]


def promotes(rec):
    return ("error" not in rec and not rec.get("fail_detail")
            and rec.get("comparable", 0) >= 4
            and rec.get("blocks_covered") == rec.get("blocks_total"))


def main():
    outp = HERE.parent / "fy-sweep.json"
    out = {}
    if outp.exists():
        out = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    led = json.loads((DECOMP / "ledger.json").read_text())

    # (1) verdict refresh over formed-chain promotions
    if "verdict_refresh" not in out:
        sample = {}
        ftpay = json.loads((HERE.parent / "adjudication-ft.json")
                           .read_text())
        for a, e in ftpay.items():
            if (e.get("verdict") or "").startswith("PROMOTE"):
                sample[a] = ("ft", e)
        fxpay = json.loads((HERE.parent / "adjudication-fx.json")
                           .read_text())
        fxprom = sorted(a for a, e in fxpay.items()
                        if (e.get("verdict") or "")
                        .startswith("PROMOTE"))
        for a in fxprom[::50]:
            sample[a] = ("fx", fxpay[a])
        fv = json.loads((HERE.parent / "adjudication-fv.json")
                        .read_text())
        res = {}
        for addr_s in sorted(sample):
            origin, pay_entry = sample[addr_s]
            prior = dict(fv.get(addr_s) or pay_entry)
            if not prior.get("probe_semantic_build"):
                prior["probe_semantic_build"] = "gcc13@-Os"
            if not prior.get("probe_source"):
                prior["probe_source"] = pay_entry.get(
                    "probe_source")
            try:
                rec = ft.adjudicate(addr_s, prior, img, ft.MD)
                res[addr_s] = {"origin": origin,
                               "still_promotes": promotes(rec),
                               "comparable": rec.get("comparable"),
                               "fail_detail": rec.get("fail_detail")}
            except Exception as e:
                res[addr_s] = {"origin": origin,
                               "error": f"{type(e).__name__}: {e}"}
            r = res[addr_s]
            print(f"{addr_s} ({origin}): "
                  f"{r.get('still_promotes', 'ERR')}", flush=True)
        out["verdict_refresh"] = res
        outp.write_text(json.dumps(out, indent=1))

    # (2) ae2 entry_apsr=None control on one record/case
    if "ae2_control" not in out:
        addr_s = "0x08277cac"
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        orig = img[addr - FLASH: addr - FLASH + size]
        struct = ft.derive(addr, size, img)
        regs0 = ft.base_regs(struct)
        image, pokes = ft.build_case(
            struct, "all-zero", dict(ft.PROFILES)["all-zero"], img)
        a, _, _ = ae2._run_vma(orig, addr, regs0, image, 1000,
                               cap=40000, pokes=pokes or None)
        b, _, _ = ae2._run_vma(orig, addr, regs0, image, 1000,
                               cap=40000, pokes=pokes or None,
                               entry_apsr=None)
        out["ae2_control"] = {"record": addr_s,
                              "identical": a == b}
        print(f"ae2 control: identical={a == b}", flush=True)
        outp.write_text(json.dumps(out, indent=1))

    # (3) ENTRY_REGS render control on a non-declared record:
    # render it via Sim directly (render_entryregs would
    # declare the record itself) with the declared set empty
    # vs populated with the 7 FY addresses — the render
    # consults the set by address, so the source must be
    # byte-identical.
    if "entryregs_control" not in out:
        addr_s = "0x08277cac"   # not in ENTRY_LR
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        fn = gb.Func(addr, size, ft.MD)
        gb.ENTRY_REGS.clear()
        body1, _ = gb.Sim(fn).render(f"fn_{addr:08x}")
        gb.ENTRY_REGS.update(ENTRY_LR)
        body2, _ = gb.Sim(fn).render(f"fn_{addr:08x}")
        gb.ENTRY_REGS.clear()
        out["entryregs_control"] = {"record": addr_s,
                                    "identical": body1 == body2}
        print(f"entryregs control: identical={body1 == body2}",
              flush=True)
        outp.write_text(json.dumps(out, indent=1))
    print("sweep done")


if __name__ == "__main__":
    main()
