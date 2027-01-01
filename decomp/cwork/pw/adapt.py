#!/usr/bin/env python3
"""Mechanical Kuna -> standing-candidate adaptation.
Rules (no semantic edits, no hand-fixing):
 R1 entry sub_<hex> renamed to fn_<addr>; entry return type
    becomes uint32_t; bare `return;` in the entry becomes
    `return 0;`.
 R2 entry params become uint32_t <name>, EXCEPT a param the
    body dereferences directly (*p, p[i], p->), which keeps
    its Kuna type (register-passed pointer).
 R3 callees named sub_/FUN_/func_<hex> (not defined in the
    output) become ext_<hex> with an unprototyped declaration
    `uint32_t ext_<hex>();` (the VMA link binds ext_<addr>).
    A defined helper other than the entry is renamed
    kuna_helper_<hex> and noted (multi-function output).
 R4 data identifiers dat_<hex>/DAT_<hex>/_DAT_<hex> become
    (*(uint32_t *)0x<hex>) -- the decompiler's own meaning
    (the word at that address).
 R5 a fixed prelude (stdint/stddef/stdbool + ulonglong
    typedef) is prepended.
Anything else that fails to compile is recorded as a
failure class by the driver, never edited."""
import re

PRELUDE = ("#include <stdint.h>\n#include <stddef.h>\n"
           "#include <stdbool.h>\n"
           "typedef uint64_t ulonglong;\n"
           "typedef int64_t slonglong;\n")

DEF_RE = re.compile(
    r"^([A-Za-z_][\w\s\*]*?)\b(sub|FUN|func)_([0-9a-fA-F]{6,8})"
    r"\s*\(([^)]*)\)\s*(?://[^\n]*)?\s*\{", re.M)

def adapt(raw, addr):
    notes = []
    defs = list(DEF_RE.finditer(raw))
    if not defs:
        return None, "kuna-no-function-definition", notes
    entry = None
    for d in defs:
        if int(d.group(3), 16) == addr:
            entry = d; break
    if entry is None:
        return None, "kuna-entry-not-in-output", notes
    if len(defs) > 1:
        notes.append(f"multi-function-output:{len(defs)} definitions")
    text = raw
    # R3/R4 + helper renames, longest tokens first
    defined = {int(d.group(3), 16) for d in defs}
    callees = set()
    def repl_call(m):
        hexs = m.group(1)
        a = int(hexs, 16)
        if a == addr:
            return f"fn_{addr:08x}"
        if a in defined:
            return f"kuna_helper_{a:08x}"
        callees.add(a)
        return f"ext_{a:08x}"
    text = re.sub(r"\b(?:sub|FUN|func)_([0-9a-fA-F]{6,8})\b",
                  lambda m: repl_call(m), text)
    # the entry definition was renamed by the same pass to
    # fn_<addr> only if written sub_<addr>; ensure exactly one
    # definition carries the entry name: handled by repl above
    # (sub_<addr> -> fn_<addr> everywhere incl. definition).
    # R4 context forms: &dat_H -> 0xH (address constant);
    # *dat_H -> (*(uint32_t *)0xH) (word at the address);
    # bare dat_H -> 0xH (Kuna uses dat_<hex> as the address
    # value itself, e.g. dat_H + i*4 table walks).
    for pat in (r"&\s*_?DAT_([0-9a-fA-F]{6,8})\b",
                r"&\s*dat_([0-9a-fA-F]{6,8})\b"):
        text = re.sub(pat, r"0x\1", text)
    for pat in (r"\*\s*_?DAT_([0-9a-fA-F]{6,8})\b",
                r"\*\s*dat_([0-9a-fA-F]{6,8})\b"):
        text = re.sub(pat, r"(*(uint32_t *)0x\1)", text)
    text = re.sub(r"\b_?DAT_([0-9a-fA-F]{6,8})\b", r"0x\1", text)
    text = re.sub(r"\bdat_([0-9a-fA-F]{6,8})\b", r"0x\1", text)
    # R1/R2: rewrite the entry signature
    m = re.search(r"^([A-Za-z_][\w\s\*]*?)\bfn_" + f"{addr:08x}" +
                  r"\s*\(([^)]*)\)\s*(?://[^\n]*)?\s*\{", text, re.M)
    if not m:
        return None, "adapt-entry-signature-not-found", notes
    params_raw = m.group(2).strip()
    body_start = m.end()
    # find entry body extent by brace balance
    depth = 1; i = body_start
    while i < len(text) and depth:
        if text[i] == "{": depth += 1
        elif text[i] == "}": depth -= 1
        i += 1
    body = text[body_start:i - 1]
    params = []
    if params_raw and params_raw != "void":
        for p in params_raw.split(","):
            p = p.strip()
            nm = re.search(r"([A-Za-z_]\w*)\s*$", p)
            name = nm.group(1) if nm else f"a{len(params)}"
            deref = (re.search(r"\*\s*" + name + r"\b", body) or
                     re.search(r"\b" + name + r"\s*\[", body) or
                     re.search(r"\b" + name + r"\s*->", body))
            if deref and ("*" in p or "[]" in p):
                params.append(p)  # keep Kuna pointer type
                notes.append(f"param {name}: pointer type kept")
            else:
                params.append(f"uint32_t {name}")
    if not params:
        params = ["uint32_t a0", "uint32_t a1",
                  "uint32_t a2", "uint32_t a3"]
        notes.append("void params widened to a0..a3")
    body2 = body.replace("return;", "return 0;")
    if body2 != body:
        notes.append("bare return -> return 0")
    new_sig = f"uint32_t fn_{addr:08x}({', '.join(params)})\n{{"
    text = text[:m.start()] + new_sig + body2 + text[i - 1:]
    decls = "".join(f"uint32_t ext_{a:08x}();\n"
                    for a in sorted(callees))
    return PRELUDE + decls + text, None, notes
