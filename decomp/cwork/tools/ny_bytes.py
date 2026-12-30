#!/usr/bin/env python3
"""ny_bytes — Task NY byte-level recipe filter.

Worker mode (one process per language): reads selection
records as JSON lines on stdin, compiles each record's
entry section under the standing recipe and under the
NY_* env recipe (env toggled in-process between the two
compiles), and writes one JSON line per record:
{address, lang, before_len, after_len, identical,
before_sha, after_sha}. Byte-identical output means the
recipe is a no-op for that record: its executed counts
cannot change, so no daemon leg is spent on it.

  ny_bytes.py rs   (NY_RS_* in this process's env =
                    the after recipe)
  ny_bytes.py c    (NY_C_* likewise)

The compiles mirror the two fw-opt drivers' standalone
section-form compiles exactly.
"""
import hashlib
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

LANG = sys.argv[1]
RECIPE_KEYS = [k for k in os.environ
               if k.startswith(f"NY_{LANG.upper()}_")
               or k == "RUSTC_BOOTSTRAP"]
RECIPE = {k: os.environ[k] for k in RECIPE_KEYS}
for k in RECIPE_KEYS:
    del os.environ[k]

if LANG == "rs":
    import fw_opt_driver_rs as drv
else:
    import fw_opt_driver as drv
ft = drv.gi_formed.ft if hasattr(drv, "gi_formed") else drv.ft
import mj_run  # noqa: E402


def set_recipe(on):
    if on:
        os.environ.update(RECIPE)
    else:
        for k in RECIPE_KEYS:
            os.environ.pop(k, None)


def compile_rs(rec):
    cname, opt = rec["build"].split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    src = DECOMP / rec["rs_source"]
    obj = drv.rust_compile(cfg, src, opt, f"nyb_{rec['rs_symbol']}")
    return ft.cprobe.section_bytes(
        cfg, obj, rec["rs_symbol"], f"nyb_{rec['rs_symbol']}_x")


def compile_c(rec):
    mj_run.recover_c_source(rec)
    src = DECOMP / "cwork" / "mj" / "csrc" / f"{rec['c_symbol']}.c"
    cname, opt = rec["build"].split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(drv.ft.BUILD_EXTRA_FLAGS)
    tag = f"nyb_{rec['c_symbol']}_{cname}"
    obj = ft.cprobe.compile_obj(cfg, src, opt, tag,
                                flags=ft._fp_hard_flags(src))
    return ft.cprobe.section_bytes(cfg, obj, rec["c_symbol"],
                                   f"{tag}_x")


compile_one = compile_rs if LANG == "rs" else compile_c

for ln in sys.stdin:
    if not ln.strip():
        continue
    rec = json.loads(ln)
    row = {"address": rec["address"], "lang": LANG}
    try:
        set_recipe(False)
        b = compile_one(rec)
        set_recipe(True)
        a = compile_one(rec)
        set_recipe(False)
        row["before_len"] = len(b)
        row["after_len"] = len(a)
        row["before_sha"] = hashlib.sha256(b).hexdigest()[:16]
        row["after_sha"] = hashlib.sha256(a).hexdigest()[:16]
        row["identical"] = b == a
        row["status"] = "done"
    except Exception as e:
        row["status"] = "error"
        row["error"] = str(e)[:300]
    print(json.dumps(row), flush=True)
