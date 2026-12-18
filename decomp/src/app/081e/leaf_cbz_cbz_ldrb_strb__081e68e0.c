/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_cbz_ldrb_strb__081e68e0 — S865 CM4 image, flash 0x081E68E0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081e68e0__081e68e0.c.
 *
 * Original disassembly:
 *   cbz r1, .L81e68f8_081e68e0
 *   cbz r0, .L81e68f8_081e68e0
 *   ldrb r3, [r1]
 *   strb r3, [r0]
 *   ldr r3, [r1, #0x10]
 *   strb r3, [r0, #4]
 *   ldrh r3, [r1, #4]
 *   strh r3, [r0, #2]
 *   ldrb r3, [r1, #1]
 *   strb r3, [r0, #1]
 *   movs r0, #0
 *   bx lr
 *   .L81e68f8_081e68e0:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_cbz_ldrb_strb__081e68e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a1 == 0) {
        goto L81e68f8_081e68e0;
    }
    if (a0 == 0) {
        goto L81e68f8_081e68e0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint8_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) = (uint16_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)r3;
    return 0;

L81e68f8_081e68e0:
    return 0xffffffffu;
}
