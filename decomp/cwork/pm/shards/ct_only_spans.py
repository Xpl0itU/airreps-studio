#!/usr/bin/env python3
"""PM coordinator probe 2: enumerate CT-only spans (insert/replace) in the
table-region alignment for both bundles — candidate homes for a dist tail
that W3's deletion-only enumeration never looked at."""
import difflib

CT3 = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
FT3 = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/13_FTAB.bin','rb').read()
CT2 = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro2_9B47/11_CTAB.bin','rb').read()
FT2 = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro2_9B47/12_FTAB.bin','rb').read()

for name, ct, ft, tend in (('pro3', CT3, FT3, 0x280), ('pro2', CT2, FT2, 0x310)):
    a = ct[0:0x1400]
    b = ft[0:tend + 0x400]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    print(f"== {name}")
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag in ('insert', 'replace'):
            span = a[i1:i2]
            print(f"  {tag} CT[{i1:#x}:{i2:#x}] len {len(span)} plain@{j1:#x} hex {span.hex()}")
        elif tag == 'delete':
            pass  # plain-only spans: W3's deletions, already enumerated
    print()
