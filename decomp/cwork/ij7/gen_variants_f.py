#!/usr/bin/env python3
"""IJ7 fresh variants, part F (fresh attempt records 73-94)."""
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
IDENT = "Identity: returns its first argument unchanged."
for addr, sym in [('0x08296206','ret_const_0__08296206'),('0x081fce88','ret_const_0__081fce88'),
                  ('0x0834580c','ret_const_0__0834580c'),('0x08291408','ret_const_0__08291408'),
                  ('0x0829620a','ret_const_0__0829620a'),('0x082961f2','ret_const_0__082961f2'),
                  ('0x0826564c','ret_const_0__0826564c'),('0x083063e0','ret_const_0__083063e0'),
                  ('0x08246628','ret_const_0__08246628'),('0x08245274','ret_const_0__08245274')]:
    emit(addr, sym, RET0, S,
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 0;\n}}\n")
for addr, sym in [('0x082972f0','fn_082972f0'),('0x081e4f6e','fn_081e4f6e'),
                  ('0x082e3db4','fn_082e3db4'),('0x08253124','fn_08253124'),
                  ('0x08270ac4','fn_08270ac4')]:
    emit(addr, sym, IDENT, B,
         f"uint32_t {sym}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return value;\n}}\n")
emit('0x08235d22','field8_store_off0xe2__08235d22',
"Stores value as a byte at obj+0xe2; returns obj.",
B,
"""uint32_t field8_store_off0xe2__08235d22(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe2) = (uint8_t)value;
    return obj;
}
""")
emit('0x08235c82','field32_store_off0x50__08235c82',
"Stores value as a word at obj+0x50; returns nothing.",
S,
"""void field32_store_off0x50__08235c82(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)obj + 80) = value;
}
""")
emit('0x082853b0','arith_and_r0_r0_imm0xf8__082853b0',
"Returns value & 248.",
S,
"""uint32_t arith_and_r0_r0_imm0xf8__082853b0(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value & 248);
}
""")
emit('0x08364cc4','struct_init_fields__08364cc4',
"Stores value as a byte at obj+6 and value-1 as a byte at obj+5; returns obj.",
B,
"""uint32_t struct_init_fields__08364cc4(uint32_t obj, uint32_t value, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 6) = (uint8_t)value;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 5) = (uint8_t)(value - 1);
    return obj;
}
""")
emit('0x081ed06a','leaf_cbz_subs_bx__081ed06a',
"Returns value unchanged when it is 0, else value - 12.",
S,
"""uint32_t leaf_cbz_subs_bx__081ed06a(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value == 0) {
        return value;
    }
    return (value - 12);
}
""")
emit('0x0822b4a8','ret_const_6__0822b4a8',
"Returns 6 unconditionally; no parameter is read.",
S,
"uint32_t ret_const_6__0822b4a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 6;\n}\n")
emit('0x082914c4','app_fn_082914c4',
"Wrapper: forwards all four arguments to ext_0827a224 and returns its result.",
B,
"""uint32_t ext_0827a224(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082914c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0827a224(a0, a1, a2, a3);
}
""")
print('part F done')
