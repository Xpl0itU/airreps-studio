#!/usr/bin/env python3
"""Task JD variant builder.

C: replace the canonical sh_* helper block (the _shc cell +
five always_inline helpers, normalised-identical in every
copy) with an include of src/include/sh_helpers.h, the path
computed relative to the including file.

Rust: delete the private accessor copies whose normalised
body matches a shared/mod.rs export, and import them from
the shared module (wide variants under their old local
name via `as`).

Variants land in decomp/cwork/jd/variants/<address>.<ext>;
jd_run.py swaps them in at the shipped path for gating.
Accounting (lines removed) goes to variants-accounting.json.
"""
import hashlib
import json
import os
import re
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
SRC = DECOMP / "src"
JD = DECOMP / "cwork" / "jd"
VDIR = JD / "variants"
TAIL = ("v = (v >> m) | (v << (32 - m)); "
        "_shc = (int)((v >> 31) & 1u); return v; }")


def norm(s):
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    s = re.sub(r'//[^\n]*', '', s)
    return re.sub(r'\s+', ' ', s).strip()


lm = (SRC / "bt/dm2l/lm/lm_fn_082bdcac.c").read_text()
_s = lm.index('static int _shc;')
_r = lm.index('sh_ror(uint32_t v, uint32_t n)', _s)
CANON = norm(lm[_s:lm.index(TAIL, _r) + len(TAIL)])

SHARED_HASHES = {
    '46152e09': 'read_byte', '6d40307f': 'read_word',
    'b7f889f5': 'read_halfword', 'e4f31989': 'read_halfword_wide',
    '4d1f926c': 'write_byte', '2b900d8a': 'write_byte_wide',
    'e9438c02': 'write_word', 'df27c3b7': 'write_halfword',
    'f64a7944': 'write_halfword_wide', '688be46b': 'write_frame_byte',
    '87e38e70': 'write_frame_word', '3fa18592': 'write_frame_halfword'}
NAMES = {'read_byte', 'read_word', 'read_halfword', 'write_byte',
         'write_word', 'write_halfword', 'write_frame_byte',
         'write_frame_word', 'write_frame_halfword'}


def build_c(rec):
    path = DECOMP / rec['src']
    text = path.read_text()
    start = text.index('static int _shc;')
    end = text.index(TAIL, start) + len(TAIL)
    block = text[start:end]
    assert norm(block) == CANON, f"{rec['address']}: block drift"
    rel = os.path.relpath(SRC / 'include/sh_helpers.h', path.parent)
    variant = (text[:start] + f'#include "{rel}"' + text[end:])
    out = VDIR / (rec['address'] + '.c')
    out.write_text(variant)
    removed = block.count('\n') + 1 - 1
    return removed


def build_rs(rec):
    path = SRC / 'rust' / rec['file']
    lines = path.read_text().splitlines()
    hits = {}
    spans = []
    i = 0
    while i < len(lines):
        m = re.match(r'^(?:unsafe\s+)?fn\s+(\w+)', lines[i])
        if m and m.group(1) in NAMES:
            depth = 0
            j = i
            started = False
            while j < len(lines):
                depth += lines[j].count('{') - lines[j].count('}')
                if '{' in lines[j]:
                    started = True
                if started and depth <= 0:
                    break
                j += 1
            h = hashlib.sha256(
                norm('\n'.join(lines[i:j + 1])).encode()
            ).hexdigest()[:8]
            if h in SHARED_HASHES:
                hits[m.group(1)] = SHARED_HASHES[h]
                lo = i
                if lo > 0 and lines[lo - 1].strip() == '#[inline(always)]':
                    lo -= 1
                hi = j
                if hi + 1 < len(lines) and lines[hi + 1].strip() == '':
                    hi += 1
                spans.append((lo, hi))
            i = j + 1
        else:
            i += 1
    assert hits == rec['helpers'], f"{rec['address']}: {hits} != {rec['helpers']}"
    removed = sum(hi - lo + 1 for lo, hi in spans)
    drop = set()
    for lo, hi in spans:
        drop.update(range(lo, hi + 1))
    kept = [ln for k, ln in enumerate(lines) if k not in drop]
    uses = []
    for local, export in sorted(hits.items()):
        uses.append(export if export == local else f'{export} as {local}')
    ins = ['', '#[path = "shared/mod.rs"]', 'mod shared;', '',
           'use shared::{' + ', '.join(uses) + '};']
    at = next(k for k, ln in enumerate(kept) if ln.startswith('#![no_std]'))
    kept[at + 1:at + 1] = ins
    out = VDIR / (rec['address'] + '.rs')
    out.write_text('\n'.join(kept) + '\n')
    return removed - len(ins)


def main():
    VDIR.mkdir(parents=True, exist_ok=True)
    acct = {}
    for rec in json.load(open(JD / 'sel-c.json')):
        acct[rec['address']] = {'kind': 'c', 'lines_removed': build_c(rec)}
    for rec in json.load(open(JD / 'sel-rs.json')):
        acct[rec['address']] = {'kind': 'rs', 'lines_removed': build_rs(rec)}
    json.dump(acct, open(JD / 'variants-accounting.json', 'w'), indent=1)
    print('variants built:', len(acct))


if __name__ == '__main__':
    main()
