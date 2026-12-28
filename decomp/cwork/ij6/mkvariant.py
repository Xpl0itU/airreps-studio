#!/usr/bin/env python3
"""Assemble an IJ6 variant: new header comment + the shipped file's prelude
(includes, ext declarations, static helpers — everything from the first
#include line up to the entry signature) + the rewritten body supplied on
stdin as two files: header.txt and body.txt.
Usage: mkvariant.py <shipped-src> <header.txt> <body.txt> <out.c>"""
import sys

src, hdr_p, body_p, out = sys.argv[1:5]
lines = open(src).read().splitlines(keepends=True)
start = next(i for i, l in enumerate(lines) if '#include' in l)
if not lines[start].startswith('#include'):
    lines[start] = lines[start][lines[start].index('#include'):]
entry = next(i for i, l in enumerate(lines)
             if (l.startswith('uint32_t fn_') or l.startswith('uint32_t func_'))
             and '(' in l)
prelude = ''.join(lines[start:entry])
hdr = open(hdr_p).read()
body = open(body_p).read()
open(out, 'w').write(hdr + prelude + body)
print('wrote', out)
