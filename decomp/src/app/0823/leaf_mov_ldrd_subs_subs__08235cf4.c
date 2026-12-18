/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_mov_ldrd_subs_subs__08235cf4 — S865 CM4 image, flash 0x08235CF4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08235cf4__08235cf4.c.
 *
 * Original disassembly:
 *   mov r2, r0
 *   ldrd.w r0, r3, [r0, #0xc]
 *   subs r3, r3, r0
 *   subs r0, r3, #1
 *   itt mi
 *   ldrmi r3, [r2, #8]
 *   addmi r0, r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mov_ldrd_subs_subs__08235cf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);

    r3 = r3 - r0;
    r0 = r3 - 1;
    if ((int32_t)r0 < 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
        r0 = r0 + r3;
    }
    return r0;
}
