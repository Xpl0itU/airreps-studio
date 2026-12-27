import re
from pathlib import Path

def patch(src_path, dst_path, offsets, note):
    lines = Path(src_path).read_text().splitlines(True)
    out, n = [], 0
    pat = re.compile(r'\*\(uint32_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)r[0-9]+ \+ (%s)\)\)' % '|'.join(str(o) for o in offsets))
    for ln in lines:
        # only RHS loads: the expression must not be the assignment target
        def repl(m):
            nonlocal n
            n += 1
            return m.group(0).replace('*(uint32_t *)', '*(volatile uint32_t *)')
        # split at top-level '=' of an assignment statement, if any
        m = re.search(r'^(\s*[A-Za-z_][A-Za-z0-9_]*\s*(?:\+=|-=|=))', ln)
        if m and not ln.lstrip().startswith('*'):
            head, tail = ln[:m.end()], ln[m.end():]
            out.append(head + pat.sub(repl, tail))
        else:
            out.append(ln)
    text = ''.join(out)
    hdr = text.split('*/', 1)
    text = hdr[0] + '*/\n/* Task HU candidate correction: ' + note + ' */' + hdr[1] if len(hdr) == 2 else text
    Path(dst_path).write_text(text)
    print(dst_path, 'patched loads:', n)

patch('decomp/cwork/boot-cn/sim/boot_0800bb28__0800bb28.c',
      'decomp/cwork/boot-hu/boot_0800bb28.c',
      (592, 596, 600, 608, 612, 616),
      'the loads of the six polled registers at 0xA2020000+0x250/254/258/260/264/268 '
      'are volatile-qualified. The unpatched SIM render let gcc13 prove the poll loops '
      'cannot exit and emit b . at 11 sites (verified by disassembly); volatile is the '
      'faithful C form of a polled MMIO load. No other statement changed.')
patch('decomp/cwork/boot-cn/sim/boot_0800c008__0800c008.c',
      'decomp/cwork/boot-hu/boot_0800c008.c',
      (24,),
      'the two loads of the GPT counter at 0xA2130418 ([r5+0x18]) are volatile-qualified; '
      'the unpatched SIM render compiled the wait loop to a b . spin (verified by '
      'disassembly). No other statement changed.')
