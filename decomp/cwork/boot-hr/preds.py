import json, sys
insns = {int(k,16): v for k,v in json.load(open('decomp/cwork/boot-hr/parser-insns.json')).items()}
addrs = sorted(insns)
import re
for ts in sys.argv[1:]:
    t = int(ts, 16)
    print(f"== 0x{t:08x}:")
    for a in addrs:
        mn, ops = insns[a]
        m = re.search(r'#0x([0-9a-f]+)', ops)
        if m and int(m.group(1),16) == t and (mn.replace('.w','').startswith('b') or mn.startswith('cb')):
            print(f"    0x{a:08x}  {mn} {ops}")
    prev = [a for a in addrs if a < t]
    if prev:
        a = prev[-1]; print(f"    fallthrough: 0x{a:08x}  {insns[a][0]} {insns[a][1]}")
