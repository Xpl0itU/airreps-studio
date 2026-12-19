#!/usr/bin/env python3
"""Task FJ staging helper: turn a generated candidate
(decomp/cwork/dp/func_<addr>__<addr>.c) into a staged
promoted source (decomp/src/app/<band>/app_fn_<addr>.c)
in the FG2 form: FG2 proof header + the generated body
from its first #include, with func_<addr> renamed to
app_fn_<addr>. The header text is supplied per record
by the caller (a file), so the proof wording stays a
human-authored adjudication artifact, not a template."""
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent


def stage(addr_s, header_text):
    addr = int(addr_s, 16)
    gen = (DECOMP / "cwork/dp" /
           f"func_{addr:08x}__{addr:08x}.c").read_text()
    i = gen.index("#include <stdint.h>")
    body = gen[i:]
    body = body.replace(f"func_{addr:08x}", f"app_fn_{addr:08x}")
    out = DECOMP / "src/app" / f"{addr >> 16:04x}" / \
        f"app_fn_{addr:08x}.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(header_text.rstrip() + "\n\n" + body)
    return out


if __name__ == "__main__":
    addr_s, header_file = sys.argv[1], sys.argv[2]
    out = stage(addr_s, Path(header_file).read_text())
    print(out)
