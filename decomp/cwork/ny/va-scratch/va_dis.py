#!/usr/bin/env python3
"""va_dis: compile sample records under standing + after recipes
(mirroring ny_bytes), dump section bytes + Capstone summary."""
import hashlib, json, os, sys
from pathlib import Path
HERE = Path('decomp/cwork/tools').resolve()
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(DECOMP/'tools')); sys.path.insert(0, str(DECOMP/'tools'/'fw-opt'))
import mj_run  # noqa
OUT = Path('decomp/cwork/ny/va-scratch/dis'); OUT.mkdir(parents=True, exist_ok=True)

def compile_rs(rec, recipe_env):
    import fw_opt_driver_rs as drv
    ft = drv.gi_formed.ft if hasattr(drv,'gi_formed') else drv.ft
    cname, opt = rec['build'].split('@')
    cfg = dict(ft.cprobe.COMPILERS[cname])
    src = DECOMP / rec['rs_source']
    obj = drv.rust_compile(cfg, src, opt, f"va_{rec['rs_symbol']}")
    return ft.cprobe.section_bytes(cfg, obj, rec['rs_symbol'], f"va_{rec['rs_symbol']}_x")

def compile_c(rec, recipe_env):
    import fw_opt_driver as drv
    ft = drv.gi_formed.ft if hasattr(drv,'gi_formed') else drv.ft
    mj_run.recover_c_source(rec)
    src = DECOMP/'cwork'/'mj'/'csrc'/f"{rec['c_symbol']}.c"
    cname, opt = rec['build'].split('@')
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg['extra'] = list(cfg.get('extra',[])) + ['-include', str(HERE/'ghidra_types.h')] + list(drv.ft.BUILD_EXTRA_FLAGS)
    tag = f"va_{rec['c_symbol']}_{cname}"
    obj = ft.cprobe.compile_obj(cfg, src, opt, tag, flags=ft._fp_hard_flags(src))
    return ft.cprobe.section_bytes(cfg, obj, rec['c_symbol'], f"{tag}_x")

def summ(b):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail=False
    insns = list(md.disasm(b, 0))
    from collections import Counter
    c = Counter(i.mnemonic for i in insns)
    return {'len': len(b), 'n_insns': len(insns),
            'strb': c.get('strb',0), 'strh': c.get('strh',0), 'str': c.get('str',0)+c.get('strd',0),
            'stm': c.get('stm',0)+c.get('stmia',0), 'bl': c.get('bl',0), 'blx': c.get('blx',0),
            'b_back': sum(1 for i in insns if i.mnemonic.startswith('b') and i.op_str.startswith('#0x') and int(i.op_str[3:],16) < i.address),
            'hist': dict(c.most_common(12))}

sel = {r['address']: r for r in json.load(open('decomp/cwork/ny/va-scratch/pool-sel-full.json'))}
jobs = json.load(open(sys.argv[1]))  # [{address, lang, recipe_env}]
for job in jobs:
    rec = sel[job['address']]; lang = job['lang']
    env = job.get('env', {})
    keys = [k for k in list(os.environ) if k.startswith('NY_C_') or k.startswith('NY_RS_') or k in ('RUSTC_BOOTSTRAP','NY_RS_TARGET_DIR')]
    saved = {k: os.environ.pop(k) for k in keys}
    try:
        fn = compile_rs if lang=='rs' else compile_c
        b = fn(rec, {})
        os.environ.update(env)
        a = fn(rec, env)
    finally:
        for k in list(os.environ):
            if k.startswith('NY_C_') or k.startswith('NY_RS_') or k in ('RUSTC_BOOTSTRAP','NY_RS_TARGET_DIR'): del os.environ[k]
        os.environ.update(saved)
    tag = f"{job['address'][2:]}_{lang}"
    (OUT/f'{tag}_before.bin').write_bytes(b); (OUT/f'{tag}_after.bin').write_bytes(a)
    row = {'address': job['address'], 'lang': lang, 'env': env, 'before': summ(b), 'after': summ(a), 'identical': b==a}
    print(json.dumps(row), flush=True)
    with open('decomp/cwork/ny/va-scratch/dis-summary.jsonl','a') as f: f.write(json.dumps(row)+'\n')
