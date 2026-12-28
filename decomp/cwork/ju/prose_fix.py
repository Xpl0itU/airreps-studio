#!/usr/bin/env python3
"""Task JU prose pass for frame-fix variants: remove the
dangling static doc lines and the now-false persistence
claims about THIS port's frame (claims about the C's
frame stay — they are true of the C)."""
import re, sys
from pathlib import Path

NOTE = ("// Task JU frame-model fix: the frame is a stack\n"
        "// local (MaybeUninit, initialised by the entry's\n"
        "// volatile zeroing) rather than a static, so this\n"
        "// object carries no .bss section.\n")

for name in sys.argv[1:]:
    p = Path("decomp/cwork/ju/variants") / name
    t = p.read_text()
    orig = t
    # dangling doc line for the removed static
    t = t.replace("/// Frame backing store (the C's function-local static).\n", "")
    # wrapped + inline persistence claims about the port's frame
    t = re.sub(r"the persistent\s*\n(\s*//[/!]? )frame", "the frame", t)
    t = t.replace("the persistent frame", "the frame")
    t = t.replace("persistent frame's", "frame's")
    t = t.replace("in the persistent frame", "in the frame")
    t = t.replace("Volatile zeroing of the static frame's",
                  "Volatile zeroing of the frame's")
    t = t.replace("the static frame", "the frame")
    # insert the JU note where the static declaration was:
    # directly before the first blank-line-separated item that
    # followed it — approximated by anchoring on the entry fn
    # or the first /// doc after the extern block. We anchor on
    # the extern block's closing brace if the note is absent.
    if "Task JU frame-model fix" not in t:
        m = re.search(r"(extern \"C\" \{[^}]*\}\n)\n", t)
        if m:
            t = t[:m.end()] + NOTE + "\n" + t[m.end():]
    if t != orig:
        p.write_text(t)
        print("prose-fixed", name)
    else:
        print("NO CHANGE", name)
