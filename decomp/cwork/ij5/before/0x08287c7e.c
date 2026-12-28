/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * struct_init_fields__08287c7e — S865 CM4 image, flash 0x08287C7E, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08287c7e__08287c7e.c.
 *
 * Original disassembly:
 *   cbz r0, .L8287c88_08287c7e
 *   movs r3, #0
 *   strh r3, [r0, #0xc]
 *   strh r3, [r0, #0x10]
 *   strb r3, [r0, #0x1c]
 *   .L8287c88_08287c7e:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08287c7e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L8287c88_08287c7e;
    }
    r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1c) = (uint8_t)r3;

L8287c88_08287c7e:
    return a0;
}
