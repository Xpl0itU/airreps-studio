/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * leaf_ldr_subs_subs_itt__08302bc0 — S865 CM4 image, flash 0x08302BC0, 20 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08302bc0__08302bc0.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   subs r1, r3, r1
 *   subs r1, #1
 *   itt mi
 *   ldrmi r3, [r0, #4]
 *   addmi r1, r1, r3
 *   ldr r3, [r0]
 *   ldr.w r0, [r3, r1, lsl #2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_subs_subs_itt__08302bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = r3 - a1;

    r1 = r1 - 1;
    if ((int32_t)r1 < 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
        r1 = r1 + r3;
    }
    r3 = *(uint32_t *)(uintptr_t)a0;
    return *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r1 << 2));
}
