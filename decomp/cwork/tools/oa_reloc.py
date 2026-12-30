#!/usr/bin/env python3
"""oa_reloc — Task OA shared relocation primitive.

The relocated candidate compile: a Rust port linked at a
CAVE address instead of its stock entry, extracted with
ft_formed._link_extract exactly as the standing driver's
VMA_LINK path extracts at the entry (text + trailing
rodata at their linked offsets). Execution relocation is
the other half: ft_formed.CAND_ADDR (Task OA) makes the
ae2run pair jobs run the candidate blob at the cave while
the original runs at the entry.

Used by oa_gate_driver.py (the relocated full gate) and
oa_fn_diff.py (the relocated LZ differential). The standing
in-place paths are untouched: nothing here runs unless a
caller installs the patched compile and sets CAND_ADDR.
"""
from pathlib import Path


def make_relocated_compile(RS, cave):
    """Wrap fw_opt_driver_rs's machinery: returns a
    compile_candidate(cfg, src, opt, symbol, addr, span, tag)
    that links .rs candidates at `cave` (addr is the stock
    entry, used for everything except the link base and the
    prefix geometry, which follow the cave). Non-.rs sources
    delegate to the chain's original compile_candidate."""
    ft = RS.ft

    def oa_compile_candidate(cfg, src, opt, symbol, addr, span,
                              tag):
        if Path(src).suffix != ".rs":
            return RS._orig_compile_candidate(
                cfg, src, opt, symbol, addr, span, tag)
        if RS.RS_ENTRY_SYMBOL is not None:
            symbol = RS.RS_ENTRY_SYMBOL
        obj = RS.rust_compile(cfg, Path(src), opt, tag)
        if RS._uses_float(Path(src)):
            RS._check_fp_libcalls_rs(cfg, obj, addr)
        prefixed = ft.PREFIX_MOD4_2 and cave % 4 == 2
        if prefixed:
            merged = RS._prefixed_obj(cfg, obj, symbol, tag)
            data = ft._link_extract(cfg, merged, symbol, cave,
                                    span, tag, cave - 2)
            assert data[:2] == b"\x00\xbf", data[:4].hex()
            data = data[2:]
        else:
            data = ft._link_extract(cfg, obj, symbol, cave,
                                    span, tag, cave)
        return data

    return oa_compile_candidate
