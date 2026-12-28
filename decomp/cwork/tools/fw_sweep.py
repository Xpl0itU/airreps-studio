#!/usr/bin/env python3
"""fw_sweep — Task FW regression sweep for the two convicted
fixes, over already-promoted records that share the shapes'
preconditions:
  A (trap flag): compile each sampled promotion's candidate
     with and without -fno-isolate-erroneous-paths-dereference
     + -fno-delete-null-pointer-checks. The flag may only
     change codegen where the base candidate contains a udf
     trap site; byte-identical or differs-with-base-udf are
     the only acceptable outcomes.
  B (prefix surgery): for sampled promotions at addr % 4 == 2,
     compile base vs prefixed. Any byte change must be a
     pc-relative displacement correction; FT's own mod-4-2
     promotions are additionally re-adjudicated under the
     fixed ft_formed machinery and must still promote.
Sample: all 12 FT promotions + a systematic sample of
FQ/FR/FS promotions (every 13th) + every mod-4-2 promotion
in those payloads. Output: fw-sweep.json.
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


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ft = _load("ft_formed", "ft_formed.py")
fc = _load("fw_classify", "fw_classify.py")

FLAGS = ["-fno-isolate-erroneous-paths-dereference",
         "-fno-delete-null-pointer-checks"]


def compile_as(prior, addr_s, extra=(), prefixed=False):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + list(extra)
    symbol = f"fn_{addr:08x}"
    if prefixed:
        return ft.compile_prefixed(cfg, src, opt, symbol,
                                   f"fws_{symbol}_{cname}")
    obj = cprobe.compile_obj(cfg, src, opt, f"fws_{symbol}_{cname}")
    return cprobe.section_bytes(cfg, obj, symbol,
                                f"fws_{symbol}_x")


def main():
    img = cprobe.IMAGE.read_bytes()
    prom = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json", "adjudication-ft.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a, e in d.items():
            if (e.get("verdict") or "").startswith("PROMOTE"):
                prom[a] = e
    addrs = sorted(prom)
    sample = set(addrs[::13])
    sample |= {a for a in addrs if int(a, 16) % 4 == 2}
    ftprom = {a for a, e in json.loads(
        (HERE.parent / "adjudication-ft.json").read_text()
    ).items() if (e.get("verdict") or "").startswith("PROMOTE")}
    sample |= ftprom
    out = {"sample": [], "flag_diffs": [], "surgery_diffs": [],
           "ft_readjudicated": {}}
    for addr_s in sorted(sample):
        prior = prom[addr_s]
        addr = int(addr_s, 16)
        try:
            base = compile_as(prior, addr_s)
            flag = compile_as(prior, addr_s, extra=FLAGS)
        except Exception as e:
            out["sample"].append({"addr": addr_s,
                                  "error": str(e)[:100]})
            continue
        rec = {"addr": addr_s, "mod4": addr % 4,
               "flag_identical": base == flag}
        if base != flag:
            st = fc.cand_static(base, addr)
            rec["base_has_udf"] = st["has_udf"]
            out["flag_diffs"].append(rec)
        if addr % 4 == 2:
            try:
                pfx = compile_as(prior, addr_s, prefixed=True)
                rec["surgery_identical"] = base == pfx
                if base != pfx:
                    out["surgery_diffs"].append(
                        {"addr": addr_s, "base_len": len(base),
                         "pfx_len": len(pfx)})
            except Exception as e:
                rec["surgery_error"] = str(e)[:100]
        out["sample"].append(rec)
        print(addr_s, "flag_same", rec["flag_identical"],
              "surgery_same", rec.get("surgery_identical"),
              flush=True)
    # C (VMA link build): section extraction vs linked
    # candidate for every sampled promotion. The FQ/FR/FS
    # proofs ran on the std chain's linked build already, so
    # a difference there is informational; for FT promotions
    # (proven on section extraction) a difference is covered
    # by the re-adjudication below.
    out["vma_diffs"] = []
    for addr_s in sorted(sample):
        prior = prom[addr_s]
        addr = int(addr_s, 16)
        if not prior.get("probe_semantic_build"):
            out.setdefault("vma_errors", {})[addr_s] = \
                "no probe_semantic_build recorded"
            continue
        src = DECOMP / prior["probe_source"]
        cname, opt = prior["probe_semantic_build"].split("@")
        cfg = dict(cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        try:
            obj = cprobe.compile_obj(cfg, src, opt,
                                     f"fws_vma_{addr:08x}")
            sec = cprobe.section_bytes(
                cfg, obj, f"fn_{addr:08x}", f"fws_vma_{addr:08x}_s")
            vma = cprobe.vma_bytes(cfg, obj, f"fn_{addr:08x}",
                                   addr, 0, f"fws_vma_{addr:08x}_v")
            if sec != vma:
                out["vma_diffs"].append(addr_s)
        except Exception as e:
            out.setdefault("vma_errors", {})[addr_s] = \
                str(e)[:100]
        print(addr_s, "vma_same", addr_s not in
              out["vma_diffs"], flush=True)
    # FT mod-4-2 + all FT promotions re-adjudicated under the
    # fixed machinery (verdict-refresh check, not a re-judge of
    # the FT payload)
    ft.BUILD_EXTRA_FLAGS = FLAGS
    ft.PREFIX_MOD4_2 = True
    ft.VMA_LINK = True
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    for addr_s in sorted(ftprom):
        try:
            r = ft.adjudicate(addr_s, prom[addr_s], img, md)
            ok = (not r["fail_detail"] and r["comparable"] >= 4
                  and r["blocks_covered"] == r["blocks_total"])
            out["ft_readjudicated"][addr_s] = {
                "still_promotes": ok,
                "comparable": r["comparable"],
                "fail_detail": r["fail_detail"],
                "cov": f"{r['blocks_covered']}/{r['blocks_total']}"}
        except Exception as e:
            out["ft_readjudicated"][addr_s] = {
                "error": f"{type(e).__name__}: {e}"}
        print("ft-recheck", addr_s,
              out["ft_readjudicated"][addr_s], flush=True)
    (HERE.parent / "fw-sweep.json").write_text(
        json.dumps(out, indent=1))
    print("wrote fw-sweep.json:",
          f"{len(out['sample'])} sampled, "
          f"{len(out['flag_diffs'])} flag diffs, "
          f"{len(out['surgery_diffs'])} surgery diffs, "
          f"{len(out['vma_diffs'])} vma diffs")


if __name__ == "__main__":
    main()
