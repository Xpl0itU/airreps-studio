#!/usr/bin/env python3
"""Prove a C-file cleanup was rename/comment-only.

Compares an original file and its cleaned version at token level:
comments are stripped, whitespace is ignored, and every identifier in
the original is mapped through the supplied rename map. The resulting
token streams must be identical — i.e. no literal, operator, keyword
or structure changed. Used as the gate for the readable-C set
(decomp/decompiled/) and the DSP Ghidra exports, where no byte-compare
exists: a rename-only edit cannot change semantics.

Usage: rename_only_check.py <original> <cleaned> <map.json>
  map.json: {"old_identifier": "new_identifier", ...}
Exit 0 = rename-only proven; exit 1 = first differing token reported.
"""
import json
import re
import sys

TOKEN = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|\d[\w.]*|==|!=|<=|>=|&&|\|\||"
                   r"\+\+|--|->|<<|>>|\+=|-=|\*=|/=|%=|&=|\|=|\^=|\S")


def tokens(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return TOKEN.findall(text)


def main():
    orig = open(sys.argv[1]).read()
    cleaned = open(sys.argv[2]).read()
    mapping = json.loads(open(sys.argv[3]).read())
    a = [mapping.get(t, t) for t in tokens(orig)]
    b = tokens(cleaned)
    if a == b:
        print(f"RENAME-ONLY OK ({len(a)} tokens)")
        return 0
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            print(f"TOKEN DIFF at {i}: orig {x!r} vs cleaned {y!r}")
            print("  context orig:   ", " ".join(a[max(0, i - 6):i + 6]))
            print("  context cleaned:", " ".join(b[max(0, i - 6):i + 6]))
            return 1
    print(f"LENGTH DIFF: orig {len(a)} tokens vs cleaned {len(b)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
