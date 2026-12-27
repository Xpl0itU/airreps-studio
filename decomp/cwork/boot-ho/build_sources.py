import sys, json, re
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
from pathlib import Path
BOOT = Path('decomp/src/boot')
UNITS = {
 0x080031a0: ([0x080031a0], [0x080031b0], 0x080031a0, 0x080031fc, 0x080031a0),
 0x08004a3e: ([0x08004a3e], [0x08004a44], 0x08004a3e, 0x08004a9c, 0x08004a3e),
 0x080084b4: ([0x080084b4], [0x080084b6], 0x080084b4, 0x080084f0, 0x080084b4),
 0x0800ac70: ([0x0800ac70], [0x0800ac72], 0x0800ac70, 0x0800acf8, 0x0800ac70),
 0x0800b6bc: ([0x0800b6bc], [0x0800b6be], 0x0800b6bc, 0x0800b7b8, 0x0800b6bc),
 0x0800b84c: ([0x0800b84c, 0x0800b8c0], [0x0800b84e], 0x0800b84c, 0x0800b8d4, 0x0800b84c),
 0x0800ba4c: ([0x0800ba4c], [0x0800ba4e], 0x0800ba4c, 0x0800bab4, 0x0800ba4c),
 0x0800a3d0: ([0x0800a3d0, 0x0800a400], [], 0x0800a3d0, 0x0800a40c, 0x0800a3d0),
 0x0800b684: ([0x0800b684, 0x0800b686], [], 0x0800b684, 0x0800b6bc, 0x0800b684),
 0x080060dc: ([0x080060dc, 0x080060e6, 0x08006106, 0x08006152, 0x0800616c, 0x0800617c], [], 0x08005e64, 0x080061d0, 0x08005e64),
 0x0800326c: ([0x0800326c], [], 0x0800326c, 0x080032d4, 0x0800326c),
 0x08008b1c: ([0x08008b1c], [], 0x08008b1c, 0x08008b38, 0x08008b1c),
 0x08006692: ([0x08006694, 0x0800669c, 0x080066a0], [], 0x08006692, 0x080067e0, 0x08006692),
 0x080067e0: ([0x080067e0, 0x08006800, 0x08006808, 0x08006824, 0x0800682c], [], 0x080067e0, 0x080068b0, 0x080067e0),
}
SINGLES = [0x0800304e, 0x0800402c, 0x0800406c, 0x08004ea0, 0x08005118,
           0x0800533c, 0x08005954, 0x08005d64, 0x08005d96, 0x080086b4,
           0x080087e0, 0x08008880, 0x08004db2, 0x0800b910, 0x080065f4]
led = json.load(open('decomp/ledger-bootregion.json'))['functions']

def func_part(text):
    i = text.index('__attribute__((section')
    return text[i:]

def helper_items(text):
    """Top-level static items (helpers) between the includes and
    the function: split by brace balance, keyed by defined name."""
    i = text.index('__attribute__((section')
    seg = text[:i]
    seg = seg[seg.index('#include'):]
    seg = '\n'.join(ln for ln in seg.splitlines()
                    if not ln.startswith('#include'))
    items = {}
    pos = 0
    while True:
        j = seg.find('static', pos)
        if j == -1:
            break
        if j > 0 and seg[j - 1] != '\n':
            pos = j + 6
            continue
        depth = 0
        k = j
        while k < len(seg):
            c = seg[k]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    k += 1
                    break
            elif c == ';' and depth == 0:
                k += 1
                break
            k += 1
        item = seg[j:k].strip()
        m = re.search(r'\b(sh_\w+|_f32|_u32f|_shc)\b', item)
        if m:
            items[m.group(1)] = item
        pos = k
    return items

def header_of(text):
    i = text.index('#include')
    return text[:i]

built = {}
for head, (entries, members, olo, ohi, glo) in UNITS.items():
    parts = []
    extdecls = []
    hitems = {}
    for e in entries:
        p, m = ho.gen(e, glo, ohi)
        text = Path(p).read_text()
        fp = func_part(text)
        for d in re.findall(r"uint32_t ext_[0-9a-f]+\([^)]*\);\n", text):
            if d not in extdecls: extdecls.append(d)
        for name, item in helper_items(text).items():
            hitems.setdefault(name, item)
        parts.append((e, fp))
        built[e] = {'unit': head, 'meta': m}
    helpers = '\n'.join(hitems[k] for k in sorted(hitems)) + ('\n' if hitems else '')
    hdr = (f"/*\n * boot_{head:08x} — shared-body unit, flash span "
           f"[0x{olo:08x}, 0x{ohi:08x}).\n * Task HO: the fragment family "
           f"is converted as ONE unit at the whole\n * parent extent; "
           f"every entry below was proven as an entry by\n * "
           f"bootregion_probe.py (per-entry cases, coverage over the\n"
           f" * union body). See decomp/cwork/RESULTS-HO.md.\n */\n"
           f"#include <stdint.h>\n#include <stddef.h>\n\n")
    body = hdr + ''.join(extdecls) + helpers + '\n' + '\n'.join(fp for _, fp in parts)
    out = BOOT / f"boot_{head:08x}.c"
    out.write_text(body)
    print('unit file', out, 'entries', [hex(e) for e in entries])
for a in SINGLES:
    size = led[f"0x{a:08x}"]['size']
    p, m = ho.gen(a, a, a + size)
    out = BOOT / f"boot_{a:08x}.c"
    out.write_text(Path(p).read_text())
    built[a] = {'unit': a, 'meta': m}
    print('single file', out)
# 0x080031fc: append the second routine (0x08003216) to HN's file
p, m = ho.gen(0x08003216, 0x080031fc, 0x08003230)
fp = func_part(Path(p).read_text())
f31 = BOOT / 'boot_080031fc.c'
t = f31.read_text()
t += ("\n/* Task HO: second routine of the extent, entered at "
      "0x08003216\n * (counter accumulate over the struct at "
      "0x04015000 +0x168),\n * proven as an entry of the parent "
      "extent in this tranche. */\n" + fp)
f31.write_text(t)
built[0x08003216] = {'unit': 0x080031fc, 'meta': m}
print('31fc extended')
json.dump({f"0x{k:08x}": {'unit': f"0x{v['unit']:08x}", 'meta': v['meta']} for k, v in built.items()},
          open('decomp/cwork/boot-ho/built.json', 'w'), indent=1)
print('built entries:', len(built))
