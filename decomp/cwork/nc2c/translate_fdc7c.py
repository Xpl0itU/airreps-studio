#!/usr/bin/env python3
"""Mechanical translator: gen_band render C -> Rust state machine
for lc_fn_082fdc7c (Task NC2-C). Translates the render's register
machine one statement at a time: registers/flags as locals, labels
as match arms, goto as _pc assignment + continue. Memory ops go
through the shared JD helpers; sh_* helpers are local copies that
also model the _shc carry cell exactly as the C does.
Any statement shape it does not recognise aborts the translation.
"""
import re
import sys

SRC = "decomp/src/bt/lc/lc_fn_082fdc7c.c"

text = open(SRC).read()
body = text[text.index("uint32_t lc_fn_082fdc7c(uint32_t a0"):]
# drop everything up to the first goto (declarations + frame zero)
body = body[body.index("goto L082fdc7c;") + len("goto L082fdc7c;"):]
body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)

# ---- split into blocks by labels -------------------------------------
parts = re.split(r"\n(L[0-9a-f]+):\n", "\n" + body)
# parts[0] is empty; then label, content, label, content...
blocks = []
for i in range(1, len(parts), 2):
    blocks.append([parts[i], parts[i + 1]])
labels = [b[0] for b in blocks]
lidx = {l: i for i, l in enumerate(labels)}

# ---- statement splitter ----------------------------------------------
def split_stmts(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        cur += ch
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0 and cur.strip().startswith(("if", "switch", "{")):
                out.append(cur.strip())
                cur = ""
                continue
        elif ch == ";" and depth == 0:
            out.append(cur.strip())
            cur = ""
    if cur.strip():
        out.append(cur.strip())
    return [x for x in out if x]

# ---- expression translation ------------------------------------------
def strip_u(e):
    return re.sub(r"(0x[0-9A-Fa-f]+|\d+)u\b", r"\1", e)

def call_args(s, i):
    """s[i] == '('; return (inner, next_index)."""
    depth, j = 0, i
    while True:
        if s[j] == "(":
            depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0:
                return s[i + 1:j], j + 1
        j += 1

def split_top(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return [x.strip() for x in out]

LOAD = [
    (r"\*\(volatile int16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", "(((read_halfword_wide({a} + {o}) as i16) as i32) as u32)"),
    (r"\*\(volatile int16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\)", "(((read_halfword_wide({a}) as i16) as i32) as u32)"),
    (r"\*\(volatile uint8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)", "read_byte({a} + {o})"),
    (r"\*\(volatile uint8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)", "read_byte({a})"),
    (r"\*\(volatile int8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)", "read_sbyte_wide({a} + {o})"),
    (r"\*\(volatile int8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)", "read_sbyte_wide({a})"),
    (r"\*\(volatile uint16_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)", "read_halfword_wide({a} + {o})"),
    (r"\*\(volatile uint16_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)", "read_halfword_wide({a})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)", "read_word({a} + {o})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)", "read_word({a})"),
    (r"\*\(volatile uint8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", "read_byte({a} + {o})"),
    (r"\*\(volatile uint8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\)", "read_byte({a})"),
    (r"\*\(volatile int8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", "read_sbyte_wide({a} + {o})"),
    (r"\*\(volatile int8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\)", "read_sbyte_wide({a})"),
    (r"\*\(volatile uint16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", "read_halfword_wide({a} + {o})"),
    (r"\*\(volatile uint16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\)", "read_halfword_wide({a})"),
    (r"\*\(volatile uint32_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", "read_word({a} + {o})"),
    (r"\*\(volatile uint32_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\)", "read_word({a})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)_ea\)", "read_word(_ea)"),
    (r"\*\(uint32_t \*\)\(_frame \+ (\d+)\)", "read_frame_word(bp, {o})"),
    (r"\*\(uint32_t \*\)\(\(uint8_t \*\)\(_frame \+ (\d+)\) \+ 4\)", "read_frame_word(bp, {o} + 4)"),
    (r"\*\(volatile int16_t \*\)\(\(_frame \+ (\d+)\)\)", "(((read_frame_halfword(bp, {o}) as i16) as i32) as u32)"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(\(_frame \+ (\d+)\)\) \+ 4\)", "read_frame_word(bp, {o} + 4)"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\) \+ 4\)", "read_word({a} + {o} + 4)"),
    (r"\*\(volatile uint32_t \*\)\(\(_frame \+ (\d+)\)\)", "read_frame_word(bp, {o})"),
    (r"\*\(volatile uint16_t \*\)\(\(_frame \+ (\d+)\)\)", "read_frame_halfword(bp, {o})"),
    (r"\*\(volatile uint8_t \*\)\(\(_frame \+ (\d+)\)\)", "read_frame_byte(bp, {o})"),
]

def expr(e):
    e = e.strip()
    # frame address-of forms
    e = re.sub(r"\(uint32_t\)\(uintptr_t\)\(_frame \+ (\d+)\)", r"((bp as u32) + \1)", e)
    e = re.sub(r"\(uintptr_t\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\)", r"(\1 + \2)", e)
    e = re.sub(r"\(uintptr_t\)\(_frame \+ (\d+)\)", r"((bp as u32) + \1)", e)
    # loads
    for pat, tpl in LOAD:
        def rep(m):
            if "{a}" in tpl and "{o}" in tpl:
                return tpl.format(a=expr(m.group(1)), o=m.group(2))
            if "{a}" in tpl:
                return tpl.format(a=expr(m.group(1)))
            if "{o}" in tpl:
                return tpl.format(o=m.group(1))
            return tpl
        e2 = re.sub(pat, rep, e)
        e = e2
    # sh_* calls (balanced); scan forward so the inserted
    # 3-arg form is never re-matched
    for fn in ("sh_lsl", "sh_lsr", "sh_asr", "sh_ror", "sh_rrx"):
        pos = 0
        while True:
            i = e.find(fn + "(", pos)
            if i < 0:
                break
            inner, nxt = call_args(e, i + len(fn))
            args = split_top(inner)
            if len(args) == 3:
                pos = nxt
                continue
            rep = f"{fn}({expr(args[0])}, {expr(args[1])}, &mut _shc)"
            e = e[:i] + rep + e[nxt:]
            pos = i + len(rep)
    # chained casts first: (uint32_t)(int32_t)(GROUP) and kin
    while True:
        m = re.search(r"\((uint32_t|int32_t)\)\((uint32_t|int32_t)\)\(", e)
        if not m:
            break
        inner, nxt = call_args(e, m.end() - 1)
        core = expr(inner)
        if (m.group(1), m.group(2)) == ("uint32_t", "int32_t"):
            rep = f"(({core}) as i32) as u32"
        elif (m.group(1), m.group(2)) == ("int32_t", "uint32_t"):
            rep = f"(({core}) as u32) as i32"
        elif m.group(1) == "int32_t":
            rep = f"({core}) as i32"
        else:
            rep = f"({core})"
        e = e[:m.start()] + rep + e[nxt:]
    # casts
    out, i = "", 0
    # generic cast elimination via balance scan
    res = ""
    i = 0
    while i < len(e):
        m = re.match(r"\((uint32_t|int32_t|uint8_t|uint16_t|int)\)", e[i:])
        if m and i + m.end() < len(e):
            inner, nxt = call_args(e, i + m.end() - 1 + 1) if False else (None, None)
            # the cast applies to the following parenthesised group or atom
            j = i + m.end()
            if e[j] == "(":
                inner, nxt = call_args(e, j)
                core = expr(inner)
            else:
                m2 = re.match(r"[A-Za-z_0-9]+", e[j:])
                core = m2.group(0)
                nxt = j + m2.end()
            t = m.group(1)
            if t == "uint32_t":
                res += f"({core})"
            elif t == "int32_t":
                res += f"(({core}) as i32)"
            elif t == "uint8_t":
                res += f"((({core}) as u8) as u32)"
            elif t == "uint16_t":
                res += f"((({core}) as u16) as u32)"
            else:
                res += f"(({core}) as i32)"
            i = nxt
        else:
            res += e[i]
            i += 1
    e = res
    e = e.replace("CASTSI(", "(((")  # CASTSI artefacts: ((x) as i32) as u32 handled below
    e = re.sub(r"\(\(\((.+?)\) as i32\)\)", r"((\1) as i32)", e)
    e = strip_u(e)
    e = e.replace("lr_", "lr")
    e = re.sub(r"~(?=[0-9A-Za-z_(])", "!", e)
    return e

def cond(c):
    c = c.strip()
    c = re.sub(r"\(\s*fN != fV\s*\)", "(f_n != f_v)", c)
    c = re.sub(r"\(\s*fN == fV\s*\)", "(f_n == f_v)", c)
    c = c.replace("!fZ", "f_z == 0").replace("!fC", "f_c == 0")
    c = re.sub(r"\bfZ\b", "f_z != 0", c)
    c = re.sub(r"\bfC\b", "f_c != 0", c)
    c = re.sub(r"\bfN\b", "f_n", c)
    c = re.sub(r"\bfV\b", "f_v", c)
    return expr(c) if not any(k in c for k in ("f_z", "f_c", "f_n", "f_v")) else c

STORE = [
    (r"\*\(volatile uint8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\) = (?:\(uint8_t\))?(.+)", "write_byte_wide({a} + {o}, {v})"),
    (r"\*\(volatile uint8_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\) = (?:\(uint8_t\))?(.+)", "write_byte_wide({a}, {v})"),
    (r"\*\(volatile uint16_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\) = (?:\(uint16_t\))?(.+)", "write_halfword_wide({a} + {o}, {v})"),
    (r"\*\(volatile uint16_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\) = (?:\(uint16_t\))?(.+)", "write_halfword_wide({a}, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\) = (?:\(uint32_t\))?(.+)", "write_word({a} + {o}, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(uintptr_t\)(.+?)\) = (?:\(uint32_t\))?(.+)", "write_word({a}, {v})"),
    (r"\*\(volatile uint8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\) = \(uint8_t\)(.+)", "write_byte_wide({a} + {o}, {v})"),
    (r"\*\(volatile uint8_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\) = \(uint8_t\)(.+)", "write_byte_wide({a}, {v})"),
    (r"\*\(volatile uint16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\) = \(uint16_t\)(.+)", "write_halfword_wide({a} + {o}, {v})"),
    (r"\*\(volatile uint16_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\) = \(uint16_t\)(.+)", "write_halfword_wide({a}, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?) \+ (\d+)\)\) = \(uint32_t\)(.+)", "write_word({a} + {o}, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(\(uint8_t \*\)\(uintptr_t\)(.+?)\)\) = \(uint32_t\)(.+)", "write_word({a}, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(\(uint8_t \*\)_ea\)\) = \(uint32_t\)(.+)", "write_word(_ea, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)_ea\) = \(uint32_t\)(.+)", "write_word(_ea, {v})"),
    (r"\*\(uint32_t \*\)\(_frame \+ (\d+)\) = (.+)", "write_frame_word(bp, {o}, {v})"),
    (r"\*\(uint32_t \*\)\(\(uint8_t \*\)\(_frame \+ (\d+)\) \+ 4\) = (.+)", "write_frame_word(bp, {o} + 4, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(uint8_t \*\)\(\(_frame \+ (\d+)\)\) \+ 4\) = (?:\(uint32_t\))?(.+)", "write_frame_word(bp, {o} + 4, {v})"),
    (r"\*\(uint32_t \*\)\(\(uint8_t \*\)\(\(_frame \+ (\d+)\)\) \+ 4\) = (.+)", "write_frame_word(bp, {o} + 4, {v})"),
    (r"\*\(volatile uint32_t \*\)\(\(_frame \+ (\d+)\)\) = (?:\(uint32_t\))?(.+)", "write_frame_word(bp, {o}, {v})"),
    (r"\*\(volatile uint16_t \*\)\(\(_frame \+ (\d+)\)\) = (?:\(uint16_t\))?(.+)", "write_frame_halfword(bp, {o}, ({v}) as u16)"),
    (r"\*\(volatile uint8_t \*\)\(\(_frame \+ (\d+)\)\) = (?:\(uint8_t\))?(.+)", "write_frame_byte_wide(bp, {o}, {v})"),
]

def stmt(s):
    s = s.strip()
    if s.endswith(";") and not s.startswith(("{", "switch")):
        s = s[:-1].strip()
    if not s or s.startswith("(void)") or s == "}":
        return []
    if s == "return r0":
        return ["return r0;"]
    m = re.fullmatch(r"goto (L[0-9a-f]+)", s)
    if m:
        return [f"_pc = {lidx[m.group(1)]}; continue;"]
    m = re.fullmatch(r"if \((.+)\) goto (L[0-9a-f]+)", s, re.S)
    if m:
        return [f"if {cond(m.group(1))} {{ _pc = {lidx[m.group(2)]}; continue; }}"]
    if s.startswith("switch"):
        inner, _ = call_args(s, s.index("("))
        sw = expr(inner)
        cases = re.findall(r"case (\d+): goto (L[0-9a-f]+);", s)
        out = [f"if {sw} == {k} {{ _pc = {lidx[l]}; continue; }}" for k, l in cases]
        assert "default: return r0;" in s, s[:200]
        out.append("return r0;")
        return out
    if s.startswith("{"):
        # flag computation block
        m = re.search(r"int64_t _d = \(int64_t\)\((.+?)\) - \((.+?)\);\s*_res = \(uint32_t\)_d; fC = \(_d >= 0\);\s*fV = \(int\)\(\(\(\((.+?)\) \^ \((.+?)\)\) & \(\((.+?)\) \^ _res\)\) >> 31\) & 1; \}", s, re.S)
        if m:
            a, b = expr(m.group(1)), expr(m.group(2))
            return [f"_res = {a}.wrapping_sub({b});",
                    f"f_c = ({a} >= {b}) as i32;",
                    f"f_v = ((({a} ^ {b}) & ({a} ^ _res)) >> 31) as i32;"]
        m = re.search(r"uint64_t _s = \(uint64_t\)\((.+?)\) \+ \((.+?)\)( \+ fC)?;\s*_res = \(uint32_t\)_s; fC = \(int\)\(\(_s >> 32\) & 1u\);\s*fV = \(int\)\(\(\(\((.+?)\) \^ _res\) & \(\((.+?)\) \^ _res\)\) >> 31\) & 1; \}", s, re.S)
        if m:
            a, b = expr(m.group(1)), expr(m.group(2))
            carry = " + f_c as u64" if m.group(3) else ""
            return [f"_res = {a}.wrapping_add({b}){'.wrapping_add(f_c as u32)' if m.group(3) else ''};",
                    f"f_c = (({a} as u64 + {b} as u64{carry}) >> 32) as i32 & 1;",
                    f"f_v = ((({a} ^ _res) & ({b} ^ _res)) >> 31) as i32;"]
        raise SystemExit("unhandled flag block: " + s[:300])
    if s.startswith("if (_shc >= 0) fC = _shc"):
        return ["if _shc >= 0 { f_c = _shc; }"]
    if s.startswith("if ("):
        # IT block: if (COND) { STMTS }
        inner, nxt = call_args(s, s.index("("))
        rest = s[nxt:].strip()
        assert rest.startswith("{"), s[:200]
        body_stmts = split_stmts(rest[1:rest.rindex("}")])
        out = [f"if {cond(inner)} {{"]
        for b in body_stmts:
            out += ["    " + x for x in stmt(b.rstrip(";"))]
        out.append("}")
        return out
    # flag set lines
    m = re.fullmatch(r"fN = \(int\)\(_res >> 31\); fZ = \(_res == 0\)", s)
    if m:
        return ["f_n = (_res >> 31) as i32;", "f_z = (_res == 0) as i32;"]
    m = re.fullmatch(r"fN = \(int\)\(_res >> 31\)", s)
    if m:
        return ["f_n = (_res >> 31) as i32;"]
    # stores
    for pat, tpl in STORE:
        m = re.fullmatch(pat, s, re.S)
        if m:
            g = m.groups()
            if "{a}" in tpl and "{o}" in tpl:
                return [tpl.format(a=expr(g[0]), o=g[1], v=expr(g[2])) + ";"]
            if "{a}" in tpl:
                return [tpl.format(a=expr(g[0]), v=expr(g[1])) + ";"]
            if "{o}" in tpl:
                return [tpl.format(o=g[0], v=expr(g[1])) + ";"]
            return [tpl.format(v=expr(g[0])) + ";"]
    # assignments
    m = re.fullmatch(r"(r\d+|lr_|_res|_ea|fN|fZ|fC|fV) = (.+)", s, re.S)
    if m:
        lhs = {"lr_": "lr", "fN": "f_n", "fZ": "f_z", "fC": "f_c", "fV": "f_v"}.get(m.group(1), m.group(1))
        rhs = m.group(2)
        em = re.match(r"(ext_[0-9a-f]+)\(", rhs)
        if em:
            inner, nxt = call_args(rhs, rhs.index("("))
            assert nxt == len(rhs), rhs
            args = ", ".join(expr(a) for a in split_top(inner))
            return [f"{lhs} = unsafe {{ {em.group(1)}({args}) }};"]
        v = expr(rhs)
        if lhs not in ("f_n", "f_z", "f_c", "f_v") and (" as i32) >>" in v or v.rstrip(")").endswith(" as i32")):
            v = f"({v}) as u32"
        if lhs in ("f_n", "f_z", "f_c", "f_v") and "as i32" not in v:
            v = f"({v}) as i32"
        return [f"{lhs} = {v};"]
    raise SystemExit("unhandled statement: " + s[:300])

def fix_lit(lines):
    return [re.sub(r"\b(0x[0-9A-Fa-f]+|\d+)\.wrapping_", r"\1u32.wrapping_", ln) for ln in lines]


out = []
for li, (lab, content) in enumerate(blocks):
    stmts = split_stmts(content)
    lines = []
    for st in stmts:
        if st.rstrip(";") == "return r0" or st.startswith("return"):
            lines += fix_lit(stmt(st.rstrip(";")))
            continue
        lines += fix_lit(stmt(st.rstrip(";") if not st.startswith(("{", "if", "switch")) else st))
    out.append((li, lab, lines))

exts = sorted(set(re.findall(r"ext_[0-9a-f]+", text)))
with open("/tmp/fdc7c_gen.rs", "w") as f:
    f.write("EXTS:" + ",".join(exts) + "\n")
    for li, lab, lines in out:
        f.write(f"// {lab}\n{li} => {{\n")
        for ln in lines:
            f.write("    " + ln + "\n")
        f.write(f"    _pc = {li + 1};\n}}\n")
print("blocks:", len(out), "exts:", len(exts))
