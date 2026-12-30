#!/usr/bin/env python3
"""Splice the JV3 segment into the stock raw, optionally reverting
named placed spans back to stock bytes. Usage:
  mk_raw.py OUT.bin [addr ...]
With no addresses: the full JV3 segment. With addresses: those
records' change-set spans are restored from the stock segment."""
import json, sys
from pathlib import Path
WT = Path('/home/hatch/workspace/airreps/jv3-wt')
raw = bytearray(open('/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw', 'rb').read())
seg = open(WT / 'decomp/build/segment/865-custom/segment.bin', 'rb').read()
stock_seg = bytes(raw[0xa8000:0xa8000 + len(seg)])
out = bytearray(raw)
out[0xa8000:0xa8000 + len(seg)] = seg
if len(sys.argv) > 2:
    rep = json.load(open(WT / 'decomp/cwork/jv3/on-report-1.json'))
    base = rep['segment_base']
    if isinstance(base, str): base = int(base, 16)
    chg = {('0x%08x' % c['addr']): c['span'] for c in rep['change_set'] if c.get('class') == 'source-rust'}
    for a in sys.argv[2:]:
        span = chg[a]
        off = int(a, 16) - base
        out[0xa8000 + off:0xa8000 + off + span] = stock_seg[off:off + span]
Path(sys.argv[1]).write_bytes(bytes(out))
print('wrote', sys.argv[1], 'reverted', len(sys.argv) - 2, 'spans')
