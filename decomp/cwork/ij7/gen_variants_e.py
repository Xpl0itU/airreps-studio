#!/usr/bin/env python3
"""IJ7 fresh variants, part E (fresh attempt records 49-72)."""
import os
D = os.path.dirname(os.path.abspath(__file__))
HDR = """/*
 * {sym} — S865 stock function at 0x{addr}.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * {desc}
 */
"""
def emit(addr, sym, desc, includes, code):
    txt = HDR.format(sym=sym, addr=addr[2:].upper(), desc=desc)
    txt += "".join(f"#include <{h}>\n" for h in includes) + "\n" + code
    open(os.path.join(D, 'variants', addr + '.c'), 'w').write(txt)
B = ['stdint.h', 'stddef.h']; S = ['stdint.h']
RET0 = "Returns 0 unconditionally; no parameter is read."
RET1 = "Returns 1 unconditionally; no parameter is read."
IDENT = "Identity: returns its first argument unchanged."
for addr, sym in [('0x08271178','ret_const_0__08271178'),('0x08203004','ret_const_0__08203004'),
                  ('0x08296202','ret_const_0__08296202'),('0x082358fc','ret_const_0__082358fc'),
                  ('0x08298d5a','ret_const_0__08298d5a'),('0x082832ba','ret_const_0__082832ba'),
                  ('0x0828e9a0','ret_const_0__0828e9a0'),('0x0820300a','ret_const_0__0820300a')]:
    emit(addr, sym, RET0, S,
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 0;\n}}\n")
for addr, sym in [('0x082e6582','ret_const_1__082e6582'),('0x08296f04','ret_const_1__08296f04')]:
    emit(addr, sym, RET1, S,
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 1;\n}}\n")
for addr, sym in [('0x08281976','fn_08281976'),('0x0826bad0','fn_0826bad0'),
                  ('0x082972e8','fn_082972e8'),('0x081ece62','fn_081ece62'),
                  ('0x0823fb58','fn_0823fb58'),('0x0827c89c','fn_0827c89c'),
                  ('0x082972bc','fn_082972bc'),('0x0821082c','fn_0821082c'),
                  ('0x08249f2a','fn_08249f2a'),('0x082972e4','fn_082972e4')]:
    emit(addr, sym, IDENT, B,
         f"uint32_t {sym}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return value;\n}}\n")
emit('0x08281ee0','leaf_subs_rsbs_adcs_bx__08281ee0',
"Returns 1 when left equals right, else 0 (the shipped rsbs/adcs form computes exactly this).",
B,
"""uint32_t leaf_subs_rsbs_adcs_bx__08281ee0(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    return (right - left == 0) ? 1u : 0u;
}
""")
emit('0x082abd62','arith_adds_r0_imm0xe__082abd62',
"Returns value + 14.",
S,
"""uint32_t arith_adds_r0_imm0xe__082abd62(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value + 14);
}
""")
emit('0x08235d60','ret_const_0xe8__08235d60',
"Returns 232 unconditionally; no parameter is read.",
S,
"uint32_t ret_const_0xe8__08235d60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 232;\n}\n")
emit('0x08235ed0','field8_store_off0xe3__08235ed0',
"Stores value as a byte at obj+0xe3; returns obj.",
B,
"""uint32_t field8_store_off0xe3__08235ed0(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe3) = (uint8_t)value;
    return obj;
}
""")
print('part E done')
