#!/usr/bin/env python3
"""IJ7 fresh variants, part D (fresh attempt records 25-48)."""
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
for addr, sym in [('0x081e3964','ret_const_0__081e3964'),('0x082d3a9c','ret_const_0__082d3a9c'),
                  ('0x0826ba2a','ret_const_0__0826ba2a'),('0x08265644','ret_const_0__08265644'),
                  ('0x08265ce0','ret_const_0__08265ce0'),('0x081febf0','ret_const_0__081febf0')]:
    emit(addr, sym, RET0, S,
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 0;\n}}\n")
emit('0x082972d8','ret_const_1__082972d8',RET1,S,
"uint32_t ret_const_1__082972d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 1;\n}\n")
emit('0x082f7846','ret_const_neg1__082f7846',
"Returns -1 unconditionally; no parameter is read.", B,
"uint32_t ret_const_neg1__082f7846(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 0xffffffffu;\n}\n")
for addr, sym in [('0x082972e6','fn_082972e6'),('0x082477d6','fn_082477d6'),('0x082e2730','fn_082e2730')]:
    emit(addr, sym, IDENT, B,
         f"uint32_t {sym}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return value;\n}}\n")

emit('0x08251a5c','leaf_cbz_strb_cbz_lsrs__08251a5c',
"Stores the low byte of value at dst_lo (when non-null) and the second byte at dst_hi (when non-null); returns dst_lo.",
B,
"""uint32_t leaf_cbz_strb_cbz_lsrs__08251a5c(uint32_t dst_lo, uint32_t dst_hi, uint32_t value, uint32_t a3)
{
    if (dst_lo != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_lo + 0) = (uint8_t)value;
    }
    if (dst_hi != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_hi + 0) = (uint8_t)(value >> 8);
    }
    return dst_lo;
}
""")
emit('0x08252500','leaf_cbz_strb_cbz_lsrs__08252500',
"Stores the low byte of value at dst_lo (when non-null); when dst_hi is non-null, shifts value right 16, stores its low byte there and returns the shifted value; else returns value.",
B,
"""uint32_t leaf_cbz_strb_cbz_lsrs__08252500(uint32_t value, uint32_t dst_lo, uint32_t dst_hi, uint32_t a3)
{
    uint32_t result = value;

    if (dst_lo != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_lo + 0) = (uint8_t)result;
    }
    if (dst_hi != 0) {
        result = result >> 0x10;
        *(uint8_t *)((uint8_t *)(uintptr_t)dst_hi + 0) = (uint8_t)result;
    }
    return result;
}
""")
emit('0x08346dfc','leaf_cbz_ldrh_bx_movw__08346dfc',
"Returns 0xffff when obj is 0, else the halfword at obj-4.",
B,
"""uint32_t leaf_cbz_ldrh_bx_movw__08346dfc(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffff;
    }
    return *(uint16_t *)((uint8_t *)(uintptr_t)obj - 4);
}
""")
emit('0x0833d9bc','struct_init_fields__0833d9bc',
"Initialises the record at obj: -1 at +8, obj+8 at +0xc, +4 and +0x10, 0 at +0; returns obj.",
B,
"""uint32_t struct_init_fields__0833d9bc(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t self = obj + 8;

    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 8) = 0xffffffffu;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0xc) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10) = self;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0) = 0;
    return obj;
}
""")
emit('0x081df5c0','leaf_cmp_it_add_bx__081df5c0',
"Adds 0x80000000 to value when it is below 0x10000000; returns the result.",
B,
"""uint32_t leaf_cmp_it_add_bx__081df5c0(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value < 0x10000000u) {
        value = value + 0x80000000u;
    }
    return value;
}
""")
emit('0x08239278','leaf_cbz_movs_str_str__08239278',
"Returns -1 when guard is 0; else clears the words at dst1 and dst2 and returns 0.",
B,
"""uint32_t leaf_cbz_movs_str_str__08239278(uint32_t guard, uint32_t dst1, uint32_t dst2, uint32_t a3)
{
    if (guard == 0) {
        return 0xffffffffu;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)dst1 + 0) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)dst2 + 0) = 0;
    return 0;
}
""")
emit('0x08281f50','leaf_ldr_cbz_ldrb_ldrb__08281f50',
"Returns 1 when the word at obj is 0 or the byte at that pointer +4 equals the byte at other; else 0.",
B,
"""uint32_t leaf_ldr_cbz_ldrb_ldrb__08281f50(uint32_t obj, uint32_t other, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0);

    if (linked == 0) {
        return 1;
    }
    {
        uint32_t byte_a = *(uint8_t *)((uint8_t *)(uintptr_t)linked + 4);
        uint32_t byte_b = *(uint8_t *)((uint8_t *)(uintptr_t)other + 0);

        return (byte_a - byte_b == 0) ? 1u : 0u;
    }
}
""")
emit('0x082832fc','app_fn_082832fc',
"Calls ext_081fc740 with all four arguments, discards its result and returns 0.",
B,
"""uint32_t ext_081fc740(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082832fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fc740(a0, a1, a2, a3);
    return 0;
}
""")
emit('0x08343128','leaf_ldr_ldr_ldr_subs__08343128',
"Looks up the entry at table + index*4 and stores the difference of its words at +0x20 and +0x1c at out; returns 0.",
B,
"""uint32_t leaf_ldr_ldr_ldr_subs__08343128(uint32_t index, uint32_t out, uint32_t a2, uint32_t table)
{
    uint32_t entry = *(uint32_t *)((uint8_t *)(uintptr_t)table + (index << 2));
    uint32_t field_a = *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x20);
    uint32_t field_b = *(uint32_t *)((uint8_t *)(uintptr_t)entry + 0x1c);

    *(uint32_t *)((uint8_t *)(uintptr_t)out + 0) = field_a - field_b;
    return 0;
}
""")
emit('0x08235cd2','field16_store_off0x18__08235cd2',
"Stores halfword 0 at obj+0x18; returns obj.",
B,
"""uint32_t field16_store_off0x18__08235cd2(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint16_t *)((uint8_t *)(uintptr_t)obj + 0x18) = (uint16_t)0;
    return obj;
}
""")
emit('0x0823fca8','field8_load_r0_off0x24__0823fca8',
"Returns the byte at obj+0x24.",
B,
"""uint32_t field8_load_r0_off0x24__0823fca8(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x24);
}
""")
emit('0x082853b6','arith_and_r0_r0_imm7__082853b6',
"Returns value & 7.",
S,
"""uint32_t arith_and_r0_r0_imm7__082853b6(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value & 7);
}
""")
emit('0x0820e4aa','app_fn_0820e4aa',
"Wrapper: forwards all four arguments to ext_08309de0 and returns its result.",
B,
"""uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820e4aa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08309de0(a0, a1, a2, a3);
}
""")
print('part D done')
