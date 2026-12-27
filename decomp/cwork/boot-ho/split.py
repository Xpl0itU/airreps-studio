import json, re
from pathlib import Path
DATE = '2026-12-27'
cenp = Path('decomp/census-bootregion.json')
ledp = Path('decomp/ledger-bootregion.json')
cen = json.loads(cenp.read_text())
led = json.loads(ledp.read_text())
funcs = cen['functions']
by_addr = {f['address']: f for f in funcs}

SPLITS = [
    # orig, [(new_addr, size)], band file
    (0x080065f4, [(0x08006692, 418)], 'decomp/src/boot/boot_06000.S'),
    (0x0800b16c, [(0x0800b1ac, 428), (0x0800b358, 656)], 'decomp/src/boot/boot_0b000.S'),
]
for orig, pieces, band in SPLITS:
    o = by_addr[orig]
    total = o['size']
    bounds = [orig] + [a for a, _ in pieces] + [orig + total]
    sizes = [bounds[i + 1] - bounds[i] for i in range(len(bounds) - 1)]
    assert sizes[1:] == [s for _, s in pieces], (sizes, pieces)
    # census: shrink original, insert pieces after it
    idx = funcs.index(o)
    o['size'] = sizes[0]
    o_unc = o.get('uncertain_bytes', [])
    o['uncertain_bytes'] = [u for u in o_unc if orig - 0x08000000 <= u < orig - 0x08000000 + sizes[0]]
    new_entries = []
    for (a, s), sz in zip(pieces, sizes[1:]):
        lo = a - 0x08000000
        ne = dict(o)
        ne['address'] = a
        ne['size'] = sz
        ne['name'] = f"boot_{a:08x}"
        ne['evidence'] = ['split']
        ne['calls'] = []
        ne['caller_count'] = 0
        ne['called_by_sites'] = 0
        ne['pointer_refs'] = 0
        ne['uncertain_bytes'] = [u for u in o_unc if lo <= u < lo + sz]
        new_entries.append(ne)
    funcs[idx + 1:idx + 1] = new_entries
    # ledger: same surgery
    L = led['functions']
    lo_e = L[f"0x{orig:08x}"]
    lo_e['size'] = sizes[0]
    lo_e['uncertain_bytes'] = o['uncertain_bytes']
    for (a, s), ne in zip(pieces, new_entries):
        nl = dict(lo_e)
        nl['address'] = a
        nl['size'] = ne['size']
        nl['name'] = ne['name']
        nl['evidence'] = ['split']
        nl['calls'] = []
        nl['caller_count'] = 0
        nl['called_by_sites'] = 0
        nl['pointer_refs'] = 0
        nl['uncertain_bytes'] = ne['uncertain_bytes']
        nl.pop('retired_detail', None)
        nl['tier'] = 'asm-bytes'
        nl['c_conversion'] = {
            'by': 'Task HO', 'date': DATE, 'form': 'asm',
            'reason': (f"Task HO: extent split of 0x{orig:08x} at CN's "
                       f"recorded sound spec (dossier 9.4); bytes "
                       f"unchanged. Adjudicated as its own row in "
                       f"this tranche."),
            'results': 'decomp/cwork/results-bootregion-ho.json'}
        L[f"0x{a:08x}"] = nl
    # band .S surgery
    p = Path(band)
    lines = p.read_text().splitlines(keepends=True)
    # find split byte lines and the trailing .size of the original
    def find_byte(addr):
        pat = f"/* 0x{addr:08x}:"
        for i, ln in enumerate(lines):
            if pat in ln:
                return i
        raise KeyError(hex(addr))
    # insert from the LAST split point backwards so indices stay valid
    todo = [(a, sz) for (a, _), sz in zip(pieces, sizes[1:])]
    last_piece = pieces[-1][0]
    for a, sz in reversed(todo):
        i = find_byte(a)
        prev = pieces[[x for x, _ in pieces].index(a) - 1][0] if a != pieces[0][0] else orig
        header = (
            f"    .size boot_{prev:08x}, . - boot_{prev:08x}\n"
            f"\n"
            f"/*\n"
            f" * boot_{a:08x} — flash 0x{a:08x} (phys 0x{a - 0x08000000:05x}), {sz} bytes.\n"
            f" * Split from the former boot_{orig:08x} census extent in\n"
            f" * Task HO (CN's recorded split spec, dossier 9.4); bytes\n"
            f" * unchanged, denominator 150 -> 153.\n"
            f" * Tier asm-bytes (see file header).\n"
            f" */\n"
            f"    .section .text.func_{a:08x}, \"ax\", %progbits\n"
            f"    .global boot_{a:08x}\n"
            f"    .type boot_{a:08x}, %function\n"
            f"boot_{a:08x}:\n")
        lines[i:i] = [header]
    # rename the original's trailing .size to the last piece
    for i, ln in enumerate(lines):
        if ln.strip() == f".size boot_{orig:08x}, . - boot_{orig:08x}":
            lines[i] = ln.replace(f"boot_{orig:08x}", f"boot_{last_piece:08x}")
            break
    p.write_text(''.join(lines))
cen['summary']['function_count_total'] = len(funcs)
cenp.write_text(json.dumps(cen, indent=1))
ledp.write_text(json.dumps(led, indent=1))
print('splits applied; census rows:', len(funcs))
