/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_ldr_ldr_subs_bx__083611ee — S865 CM4 image, flash 0x083611EE, 8 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083611ee__083611ee.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   ldr r3, [r1]
 *   subs r0, r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_ldr_subs_bx__083611ee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);

    r0 = r0 - r3;
    return r0;
}
