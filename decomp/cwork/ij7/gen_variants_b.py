#!/usr/bin/env python3
"""IJ7 surplus variants, part B."""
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

emit('0x082e5fd8', 'leaf_cbz_ldrb_lsrs_subs__082e5fd8',
     "Returns obj unchanged when it is 0; else returns 1 when the top two bits of the byte at src+5 equal 1, else 0.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_cbz_ldrb_lsrs_subs__082e5fd8(uint32_t obj, uint32_t src, uint32_t a2, uint32_t a3)
{
    if (obj == 0) {
        return obj;
    }
    {
        uint32_t field = *(uint8_t *)((uint8_t *)(uintptr_t)src + 5) >> 6;

        return (field == 1) ? 1u : 0u;
    }
}
""")

emit('0x082e6088', 'field32_load_off0x11c__082e6088',
     "Returns bit 0 of the word at fixed address 0xb000011c; no parameter is read.",
     ['stdint.h', 'stddef.h'],
     """uint32_t field32_load_off0x11c__082e6088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = 0xb0000000u;
    uint32_t word = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0x11c);

    return word & 1u;
}
""")

emit('0x082e8368', 'ret_const_0x468__082e8368',
     "Returns 0x468 unconditionally; no parameter is read.",
     ['stdint.h', 'stddef.h'],
     """uint32_t ret_const_0x468__082e8368(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 0x468u;
}
""")

emit('0x082e8bb0', 'leaf_movw_bx__082e8bb0',
     "Returns 0x3768 unconditionally; no parameter is read.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_movw_bx__082e8bb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 0x3768u;
}
""")

emit('0x08302bc0', 'leaf_ldr_subs_subs_itt__08302bc0',
     "Reverse-index table lookup: slot = word at table+8 minus index minus 1, wrapped by adding the word at table+4 when negative; returns the word at table's base pointer + slot*4.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_ldr_subs_subs_itt__08302bc0(uint32_t table, uint32_t index, uint32_t a2, uint32_t a3)
{
    int32_t slot = (int32_t)(*(uint32_t *)((uint8_t *)(uintptr_t)table + 8) - index) - 1;

    if (slot < 0) {
        slot += (int32_t)*(uint32_t *)((uint8_t *)(uintptr_t)table + 4);
    }
    {
        uint32_t base = *(uint32_t *)(uintptr_t)table;

        return *(uint32_t *)((uint8_t *)(uintptr_t)base + ((uint32_t)slot << 2));
    }
}
""")

emit('0x08302be8', 'field32_load_r0_off0xc__08302be8',
     "Returns the word at obj+12.",
     ['stdint.h'],
     """uint32_t field32_load_r0_off0xc__08302be8(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint32_t *)((uint8_t *)obj + 12);
}
""")

emit('0x0830547c', 'leaf_cmp_it_rsb_bx__0830547c',
     "Returns the absolute value of value read as a signed word.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_cmp_it_rsb_bx__0830547c(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((int32_t)value < 0) {
        value = 0u - value;
    }
    return value;
}
""")

emit('0x0833a2ea', 'leaf_bic_rev_bx__0833a2ea',
     "Clears bit 27 of value and returns the byte-reversed word.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_bic_rev_bx__0833a2ea(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t word = value & ~0x08000000u;

    /* byte reverse */
    word = ((word & 0x000000ffu) << 24) | ((word & 0x0000ff00u) << 8) |
           ((word & 0x00ff0000u) >> 8) | ((word & 0xff000000u) >> 24);
    return word;
}
""")

emit('0x0833a4be', 'field16_load_off0xbc__0833a4be',
     "Copies the halfword at src+0xbc to the word at dst; returns 0.",
     ['stdint.h', 'stddef.h'],
     """uint32_t field16_load_off0xbc__0833a4be(uint32_t src, uint32_t dst, uint32_t a2, uint32_t a3)
{
    uint32_t field = *(uint16_t *)((uint8_t *)(uintptr_t)src + 0xbc);

    *(uint32_t *)((uint8_t *)(uintptr_t)dst + 0) = field;
    return 0;
}
""")

emit('0x0833d9d8', 'leaf_ldr_str_ldr_str__0833d9d8',
     "Inserts node into the linked list at list: links it after the node at list+4 in both chains, records list at node+0x10 and increments the word at list; returns list.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_ldr_str_ldr_str__0833d9d8(uint32_t list, uint32_t node, uint32_t a2, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)list + 4);
    uint32_t after;

    *(uint32_t *)((uint8_t *)(uintptr_t)node + 4) = next;
    after = *(uint32_t *)((uint8_t *)(uintptr_t)next + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 8) = after;
    *(uint32_t *)((uint8_t *)(uintptr_t)after + 4) = node;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 8) = node;
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 0x10) = list;
    *(uint32_t *)(uintptr_t)list = *(uint32_t *)(uintptr_t)list + 1;
    return list;
}
""")

emit('0x08343214', 'field32_load_r0_off0x18__08343214',
     "Returns the word at obj+24.",
     ['stdint.h'],
     """uint32_t field32_load_r0_off0x18__08343214(uint32_t obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint32_t *)((uint8_t *)obj + 24);
}
""")

emit('0x083475ec', 'leaf_mov_ldr_cmp_itttt__083475ec',
     "Unlinks the node at node+4 from its list neighbours and self-links it; returns it, or 0 when node already points to it.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_mov_ldr_cmp_itttt__083475ec(uint32_t node, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)node + 4);
    uint32_t prev;
    uint32_t next_next;

    if (node == next) {
        return 0;
    }
    prev = *(uint32_t *)((uint8_t *)(uintptr_t)next + 0);
    next_next = *(uint32_t *)((uint8_t *)(uintptr_t)next + 4);
    *(uint32_t *)((uint8_t *)(uintptr_t)prev + 4) = next_next;
    prev = *(uint32_t *)((uint8_t *)(uintptr_t)next + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)next_next + 0) = prev;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 0) = next;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 4) = next;
    return next;
}
""")

emit('0x0835b028', 'leaf_cmp_it_mov_bic__0835b028',
     "Clamps value to limit (signed), floors at 0, and returns the low byte.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_cmp_it_mov_bic__0835b028(uint32_t value, uint32_t limit, uint32_t a2, uint32_t a3)
{
    uint32_t result = value;

    if ((int32_t)result >= (int32_t)limit) {
        result = limit;
    }
    if ((int32_t)result < 0) {
        result = 0;
    }
    return result & 0xffu;
}
""")

emit('0x0835eab4', 'leaf_subs_bic_bx__0835eab4',
     "Returns (value - sub) with the top nibble cleared.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_subs_bic_bx__0835eab4(uint32_t value, uint32_t sub, uint32_t a2, uint32_t a3)
{
    uint32_t diff = value - sub;

    return diff & ~0xf0000000u;
}
""")

emit('0x083611ee', 'leaf_ldr_ldr_subs_bx__083611ee',
     "Returns the word at left minus the word at right.",
     ['stdint.h', 'stddef.h'],
     """uint32_t leaf_ldr_ldr_subs_bx__083611ee(uint32_t left, uint32_t right, uint32_t a2, uint32_t a3)
{
    uint32_t lv = *(uint32_t *)((uint8_t *)(uintptr_t)left + 0);
    uint32_t rv = *(uint32_t *)((uint8_t *)(uintptr_t)right + 0);

    return lv - rv;
}
""")
print('part B done')
