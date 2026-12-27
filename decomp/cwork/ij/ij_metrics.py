#!/usr/bin/env python3
"""Task IJ style metrics over one function's span in a shipped source.

Span = from the entry definition (`fn_<addr>(` / `func_<addr>(`)
to its matching closing brace. Metrics:
  lines        span line count
  gotos        `goto` token count in span
  casts        C cast expressions in span: `( type [*] )` where type
               is a scalar/typedef token sequence
  locals       distinct identifiers used in the span, excluding C
               keywords, type names, the entry symbol, ext_/sh_/DAT_
               externals and macro names (all-caps)
  temp_pct     % of locals matching decompiler/temp patterns:
               param_N, xVarN, auStack_*, local_*, rN (register
               names), aN (argument registers), _res/_ea/lr_,
               fN/fZ/fC/fV, fpN/fpZ/fpC/fpV
  mean_len     mean length of the locals set
"""
import json
import re
import sys

KEYWORDS = set("""auto break case char const continue default do double else
enum extern float for goto if int long register return short signed sizeof
static struct switch typedef union unsigned void volatile while bool true
false inline restrict _Bool""".split())
TYPES = set("""uint8_t uint16_t uint32_t uint64_t int8_t int16_t int32_t
int64_t uintptr_t intptr_t size_t ssize_t ptrdiff_t uint uint ushort uchar
byte undefined undefined1 undefined2 undefined4 undefined8 code""".split())
TEMP_RE = re.compile(r"""^(?:
    param_\d+ | [a-z]Var\d+ | auStack_[0-9a-fx]+ | local_[0-9a-fx]+ |
    r\d+ | a\d+ | _res | _ea | lr_ | f[NVZC] | fp[NVZC] | _d | _p
)$""", re.X)
CAST_RE = re.compile(
    r"\(\s*(?:const\s+)?(?:u?int(?:8|16|32|64)_t|uintptr_t|intptr_t|"
    r"size_t|unsigned(?:\s+(?:char|short|int|long(?:\s+long)?))?|"
    r"signed(?:\s+(?:char|short|int|long(?:\s+long)?))?|"
    r"char|short|int|long(?:\s+long)?|float|double|bool|void|"
    r"uint|ushort|uchar|byte|undefined\d?)\s*\*?\s*\)")
IDENT_RE = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")


def span_of(text, addr):
    m = re.search(r"\b(?:fn|func)_" + addr[2:].lower() + r"\s*\(", text)
    if not m:
        return None
    start = text.rfind("\n", 0, m.start()) + 1
    i = text.index("{", m.end())
    depth = 0
    j = i
    while j < len(text):
        if text[j] == "{":
            depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0:
                return text[start:j + 1]
        j += 1
    return None


def metrics(text, addr):
    span = span_of(text, addr)
    if span is None:
        return None
    entry = "fn_" + addr[2:].lower()
    entry2 = "func_" + addr[2:].lower()
    locals_ = set()
    for tok in IDENT_RE.findall(span):
        if tok in KEYWORDS or tok in TYPES:
            continue
        if tok in (entry, entry2) or tok.startswith(("ext_", "sh_")):
            continue
        if tok.isupper() or tok.startswith("DAT_"):
            continue
        locals_.add(tok)
    temp = {t for t in locals_ if TEMP_RE.match(t)}
    return {
        "lines": span.count("\n") + 1,
        "gotos": len(re.findall(r"\bgoto\b", span)),
        "casts": len(CAST_RE.findall(span)),
        "n_locals": len(locals_),
        "n_temp": len(temp),
        "temp_pct": round(100.0 * len(temp) / len(locals_), 1)
        if locals_ else 0.0,
        "mean_len": round(sum(len(t) for t in locals_) / len(locals_), 2)
        if locals_ else 0.0,
    }


if __name__ == "__main__":
    out = {}
    for path, addr in json.load(open(sys.argv[1])):
        out[addr] = metrics(open(path, errors="replace").read(), addr)
    print(json.dumps(out, indent=1))
