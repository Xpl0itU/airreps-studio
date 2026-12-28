#!/usr/bin/env python3
"""IJ7 surplus variants, part A. Each body hand-transcribed from the
shipped source in before/<addr>.c per IJ/IJ5 rules."""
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

RET0 = "Returns 0 unconditionally; no parameter is read."
RET1 = "Returns 1 unconditionally; no parameter is read."
IDENT = "Identity: returns its first argument unchanged."

for addr, sym in [('0x082961de','ret_const_0__082961de'),('0x082961e2','ret_const_0__082961e2'),
                  ('0x082961ee','ret_const_0__082961ee'),('0x082961f6','ret_const_0__082961f6'),
                  ('0x082961fa','ret_const_0__082961fa'),('0x0829620e','ret_const_0__0829620e'),
                  ('0x08296212','ret_const_0__08296212'),('0x082972c8','ret_const_0__082972c8'),
                  ('0x082972e0','ret_const_0__082972e0'),('0x082972ec','ret_const_0__082972ec'),
                  ('0x08297ea4','ret_const_0__08297ea4'),('0x082a3794','ret_const_0__082a3794'),
                  ('0x082d5124','ret_const_0__082d5124')]:
    emit(addr, sym, RET0, ['stdint.h'],
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 0;\n}}\n")
for addr, sym in [('0x08297288','ret_const_1__08297288'),('0x0829728c','ret_const_1__0829728c'),
                  ('0x08297290','ret_const_1__08297290'),('0x082972c4','ret_const_1__082972c4'),
                  ('0x082972cc','ret_const_1__082972cc'),('0x082972d2','ret_const_1__082972d2'),
                  ('0x082972dc','ret_const_1__082972dc'),('0x082ac82c','ret_const_1__082ac82c')]:
    emit(addr, sym, RET1, ['stdint.h'],
         f"uint32_t {sym}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return 1;\n}}\n")
for addr, sym in [('0x082972be','fn_082972be'),('0x082972c0','fn_082972c0'),
                  ('0x082972d6','fn_082972d6'),('0x082980ee','fn_082980ee'),
                  ('0x082de2f4','fn_082de2f4'),('0x082de564','fn_082de564'),
                  ('0x082dfc2a','fn_082dfc2a'),('0x082e2698','fn_082e2698'),
                  ('0x082e2732','fn_082e2732'),('0x082e3db6','fn_082e3db6'),
                  ('0x08345bac','fn_08345bac')]:
    emit(addr, sym, IDENT, ['stdint.h', 'stddef.h'],
         f"uint32_t {sym}(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n{{\n    return value;\n}}\n")

emit('0x08297fa0', 'app_fn_08297fa0',
     "Wrapper: forwards all four arguments to ext_0828dcce and returns its result.",
     ['stdint.h', 'stddef.h'],
     """uint32_t ext_0828dcce(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08297fa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0828dcce(a0, a1, a2, a3);
}
""")

emit('0x0829b5ce', 'field_shuffle__0829b5ce',
     "Packs a record at out: halfword 12 at +0, byte_a at +10, byte_b at +11; returns byte_a.",
     ['stdint.h', 'stddef.h'],
     """uint32_t field_shuffle__0829b5ce(uint32_t byte_a, uint32_t byte_b, uint32_t out, uint32_t a3)
{
    *(uint16_t *)((uint8_t *)(uintptr_t)out + 0) = (uint16_t)12;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xa) = (uint8_t)byte_a;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xb) = (uint8_t)byte_b;
    return byte_a;
}
""")

emit('0x0829b5de', 'scan_loop__0829b5de',
     "Returns 1 when the first three bytes at str are 'H', 'D', 'T', else 0.",
     ['stdint.h', 'stddef.h'],
     """uint32_t scan_loop__0829b5de(uint32_t str, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint8_t *p = (const uint8_t *)(uintptr_t)str;

    if (p[0] != 0x48 || p[1] != 0x44) {
        return 0;
    }
    return (p[2] == 0x54) ? 1u : 0u;
}
""")

emit('0x082b5480', 'leaf_ldrh_add_ldrh_strh__082b5480',
     "Reads the halfword offset at base, then copies four halfword fields from base+offset to dst at reordered offsets; returns base+offset.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_ldrh_add_ldrh_strh__082b5480(uint32_t base, uint32_t dst, uint32_t a2, uint32_t a3)
{
    uint32_t entry = base + *(uint16_t *)((uint8_t *)(uintptr_t)base + 0);

    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 6) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 5);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 8) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 7);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 2) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 1);
    *(uint16_t *)((uint8_t *)(uintptr_t)dst + 4) = *(uint16_t *)((uint8_t *)(uintptr_t)entry + 3);
    return entry;
}
""")

emit('0x082cc2b8', 'leaf_ldr_cbz_ldrb_cmp__082cc2b8',
     "If the word at obj is non-null and the byte it points to equals match, stores value as a byte at obj+4; returns obj.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_ldr_cbz_ldrb_cmp__082cc2b8(uint32_t obj, uint32_t value, uint32_t match, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0);

    if (next != 0) {
        uint32_t tag = *(uint8_t *)((uint8_t *)(uintptr_t)next + 0);

        if (tag == match) {
            *(uint8_t *)((uint8_t *)(uintptr_t)obj + 4) = (uint8_t)value;
        }
    }
    return obj;
}
""")

emit('0x082cf654', 'arith_adds_r0_imm0x1c__082cf654',
     "Returns value + 28.",
     ['stdint.h'],
     """uint32_t arith_adds_r0_imm0x1c__082cf654(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value + 28);
}
""")

emit('0x082d2e0c', 'struct_init_fields__082d2e0c',
     "Initialises fields of the record at obj: byte 1 at +0, word_val at +4, byte_val at +16; returns obj.",
     ['stdint.h', 'stddef.h'],
     """uint32_t struct_init_fields__082d2e0c(uint32_t obj, uint32_t byte_val, uint32_t word_val, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)obj = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x10) = (uint8_t)byte_val;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = word_val;
    return obj;
}
""")

emit('0x082d3df0', 'scan_loop__082d3df0',
     "Follows the pointer at obj+0x2ac: returns 0 if it is null or its byte at +0x31 is not 1; else returns the byte at +0xe when the byte at +0 is 3, else the byte at +0xd.",
     ['stdint.h', 'stddef.h'],
     """uint32_t scan_loop__082d3df0(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x2ac);

    if (linked == 0) {
        return 0;
    }
    if (*(uint8_t *)((uint8_t *)(uintptr_t)linked + 0x31) != 1) {
        return 0;
    }
    if (*(uint8_t *)((uint8_t *)(uintptr_t)linked + 0) == 3) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)linked + 0xe);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)linked + 0xd);
}
""")

emit('0x082d57ec', 'field32_store_off2__082d57ec',
     "Stores value as a word at base + index*4; returns base.",
     ['stdint.h', 'stddef.h'],
     """uint32_t field32_store_off2__082d57ec(uint32_t base, uint32_t value, uint32_t index, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)base + (index << 2)) = value;
    return base;
}
""")
print('part A done')
