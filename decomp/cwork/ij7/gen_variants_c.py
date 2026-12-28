#!/usr/bin/env python3
"""IJ7 fresh variants, part C (fresh attempt records 1-24)."""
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

emit('0x08246f7c','ret_const_0__08246f7c',RET0,S,
"uint32_t ret_const_0__08246f7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 0;\n}\n")
emit('0x082e5e70','fn_082e5e70',IDENT,B,
"uint32_t fn_082e5e70(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return value;\n}\n")
emit('0x082ec3ac','leaf_mvn_sdiv_bx__082ec3ac',
"Returns the signed quotient 0x7fffffff / divisor.",
B,
"""uint32_t leaf_mvn_sdiv_bx__082ec3ac(uint32_t divisor, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)((int32_t)~0x80000000u / (int32_t)divisor);
}
""")
emit('0x082d3aa0','ret_const_0__082d3aa0',RET0,S,
"uint32_t ret_const_0__082d3aa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)\n{\n    return 0;\n}\n")
emit('0x0834fa94','field32_load_off8__0834fa94',
"Returns the word at obj+8, byte-swapped.",
B,
"""uint32_t field32_load_off8__0834fa94(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t word = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 8);

    return __builtin_bswap32(word);
}
""")
emit('0x082bb808','field8_load_r0_off0x2e0__082bb808',
"Returns the byte at obj+0x2e0.",
B,
"""uint32_t field8_load_r0_off0x2e0__082bb808(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x2e0);
}
""")
emit('0x081cc234','field8_store_off0xd__081cc234',
"Stores byte 3 at obj+0xd; returns obj.",
B,
"""uint32_t field8_store_off0xd__081cc234(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xd) = (uint8_t)3;
    return obj;
}
""")
emit('0x082aeac8','scan_loop__082aeac8',
"Signed-byte comparison of the first bytes at left and right: returns 1, 0 or -1.",
B,
"""uint32_t scan_loop__082aeac8(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    int32_t lc = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)left + 0);
    int32_t rc = (int32_t)*(int8_t *)((uint8_t *)(uintptr_t)right + 0);

    if (lc > rc) {
        return 1;
    }
    if (lc < rc) {
        return 0xffffffffu;
    }
    return 0;
}
""")
emit('0x0828e88e','fn_0828e88e',
"If the halfword at src is 0, returns out unchanged; else writes a 4-byte header at out (4, 2, low nibble of the byte at src, bits 8-11 of the halfword) and returns out+4.",
B,
"""uint32_t fn_0828e88e(uint32_t out, uint32_t src, uint32_t a2, uint32_t a3)
{
    uint32_t word = *(uint16_t *)((uint8_t *)(uintptr_t)src);

    if (word == 0) {
        return out;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)out) = (uint8_t)0x00000004u;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 1) = (uint8_t)0x00000002u;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 2) =
        (uint8_t)(*(uint8_t *)((uint8_t *)(uintptr_t)src) & 0x0000000Fu);
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 3) =
        (uint8_t)((*(uint16_t *)((uint8_t *)(uintptr_t)src) >> 8) & 0x0000000Fu);
    return (out + 0x00000004u);
}
""")
emit('0x081cc1d4','struct_init_fields__081cc1d4',
"Initialises fields of the record at obj: word 0 at +0x48, byte 1 at +0x20, byte 3 at +0x19 and +0xf; returns obj.",
B,
"""uint32_t struct_init_fields__081cc1d4(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x48) = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x20) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x19) = (uint8_t)3;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xf) = (uint8_t)3;
    return obj;
}
""")
emit('0x081ccebc','leaf_cmp_b_cbz_subs__081ccebc',
"Returns 1 when value is 0 or 7, else 0 (values above 8 also give 0).",
B,
"""uint32_t leaf_cmp_b_cbz_subs__081ccebc(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value > 8) {
        return 0;
    }
    if (value == 0) {
        return 1;
    }
    return (value - 7 == 0) ? 1u : 0u;
}
""")
emit('0x082d3134','struct_init_fields__082d3134',
"Writes a 4-byte group at out+0xc: byte 1, then byte1, byte2, byte3; returns out.",
B,
"""uint32_t struct_init_fields__082d3134(uint32_t out, uint32_t byte1, uint32_t byte2, uint32_t byte3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xc) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xd) = (uint8_t)byte1;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xe) = (uint8_t)byte2;
    *(uint8_t *)((uint8_t *)(uintptr_t)out + 0xf) = (uint8_t)byte3;
    return out;
}
""")
emit('0x0820c1ae','word_copy_loop__0820c1ae',
"Appends node to the word-linked list at head: when walk_flag is 1 it first walks to the tail node; the node takes the tail's old link word and the tail links to it; returns the tail.",
B,
"""uint32_t word_copy_loop__0820c1ae(uint32_t head, uint32_t node, uint32_t walk_flag, uint32_t a3)
{
    uint32_t tail = head;

    if (walk_flag == 1) {
        uint32_t cur = head;

        for (;;) {
            uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)cur + 0);

            if (next == 0) {
                tail = cur;
                break;
            }
            cur = next;
        }
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)tail + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)tail + 0) = node;
    return tail;
}
""")
emit('0x08290f44','leaf_cbz_subs_tst_ite__08290f44',
"Returns value unchanged when it is 0; else returns 1 when value is a power of two, else 0.",
B,
"""uint32_t leaf_cbz_subs_tst_ite__08290f44(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value == 0) {
        return value;
    }
    return ((value - 1) & value) == 0 ? 1u : 0u;
}
""")
emit('0x08249f20','leaf_cmp_ite_mov_mov__08249f20',
"Returns 3 when value is 0, else 0.",
B,
"""uint32_t leaf_cmp_ite_mov_mov__08249f20(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value == 0) ? 3u : 0u;
}
""")
emit('0x08265bb4','leaf_cmp_ite_mov_mov__08265bb4',
"Returns 6 when value is 0, else 0.",
B,
"""uint32_t leaf_cmp_ite_mov_mov__08265bb4(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (value == 0) ? 6u : 0u;
}
""")
emit('0x08283306','app_fn_08283306',
"Calls ext_081fc6ec with all four arguments, discards its result and returns 0.",
B,
"""uint32_t ext_081fc6ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08283306(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fc6ec(a0, a1, a2, a3);
    return 0;
}
""")
emit('0x08255758','word_copy_loop__08255758',
"If the byte at obj is 0x53, copies the two words reached through the pointer at obj+0x10 to out1 and out2; returns obj.",
B,
"""uint32_t word_copy_loop__08255758(uint32_t obj, uint32_t out1, uint32_t out2, uint32_t a3)
{
    uint32_t linked;

    if (*(uint8_t *)((uint8_t *)(uintptr_t)obj + 0) != 0x53) {
        return obj;
    }
    linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10);
    *(uint32_t *)((uint8_t *)(uintptr_t)out1 + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)linked + 0);
    linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x10);
    *(uint32_t *)((uint8_t *)(uintptr_t)out2 + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)linked + 4);
    return obj;
}
""")
emit('0x08281a7a','leaf_ldrb_cmp_ite_ldrb__08281a7a',
"Returns the byte at obj+6 when the byte at obj+1 is 0xe, else the byte at obj+3.",
B,
"""uint32_t leaf_ldrb_cmp_ite_ldrb__08281a7a(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (*(uint8_t *)((uint8_t *)(uintptr_t)obj + 1) == 0xe) {
        return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 6);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 3);
}
""")
emit('0x0827a868','leaf_ldr_ldrh_ands_itt__0827a868',
"Reads the halfword reached through obj+0xc at +0x40: returns 0 unless its bit 14 is set, in which case it returns the inverted bit 15.",
B,
"""uint32_t leaf_ldr_ldrh_ands_itt__0827a868(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t linked = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0xc);
    uint32_t half = *(uint16_t *)((uint8_t *)(uintptr_t)linked + 0x40);
    uint32_t result = half & 0x4000u;

    if (result != 0) {
        result = ((~half) >> 0xf) & 1u;
    }
    return result;
}
""")
emit('0x0821338c','leaf_cbz_ldrb_bx_mov__0821338c',
"Returns -1 when obj is 0, else the byte at obj+0xe.",
B,
"""uint32_t leaf_cbz_ldrb_bx_mov__0821338c(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffffffffu;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0xe);
}
""")
emit('0x08239288','struct_init_fields__08239288',
"Returns -1 when obj is 0; else clears the byte at obj+0x34 and the word at obj+0x3c and returns 0.",
B,
"""uint32_t struct_init_fields__08239288(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return 0xffffffffu;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x34) = (uint8_t)0;
    *(uint32_t *)((uint8_t *)(uintptr_t)obj + 0x3c) = 0;
    return 0;
}
""")
emit('0x08235d64','leaf_cmp_ite_mvn_mov__08235d64',
"Returns ~0x1b00 when value is 0, else 0.",
B,
"""uint32_t leaf_cmp_ite_mvn_mov__08235d64(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (value == 0) {
        return ~0x1b00u;
    }
    return 0;
}
""")
emit('0x081cc0c6','struct_init_fields__081cc0c6',
"Stores byte 1 at obj+0x51 and obj+0x50; returns obj.",
B,
"""uint32_t struct_init_fields__081cc0c6(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x51) = (uint8_t)1;
    *(uint8_t *)((uint8_t *)(uintptr_t)obj + 0x50) = (uint8_t)1;
    return obj;
}
""")
print('part C done')
