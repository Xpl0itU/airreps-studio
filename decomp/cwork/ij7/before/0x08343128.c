/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_ldr_ldr_subs__08343128 — S865 CM4 image, flash 0x08343128, 16 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08343128__08343128.c.
 *
 * Original disassembly:
 *   ldr.w r2, [r3, r0, lsl #2]
 *   ldr r3, [r2, #0x20]
 *   ldr r2, [r2, #0x1c]
 *   subs r3, r3, r2
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldr_ldr_subs__08343128(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + (a0 << 2));
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x20);

    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x1c);
    r3 = r3 - r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    return 0;
}
