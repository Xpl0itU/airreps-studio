/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_ldrd_ldrb_subs__082b7c30 — S865 CM4 image, flash 0x082B7C30, 28 bytes.
 * Module: bt/dm2l/ll [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082b7c30__082b7c30.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r2, r4, [r0, #0x1c]
 *   ldrb r3, [r0, #9]
 *   subs r1, r2, r1
 *   ldrb r2, [r0]
 *   ldr r0, [r0, #0x24]
 *   subs r3, #1
 *   mla.w r3, r4, r3, r1
 *   subs r2, #1
 *   mla.w r0, r0, r2, r3
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_ldrd_ldrb_subs__082b7c30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 9);
    uint32_t r1 = r2 - a1;
    uint32_t r0;

    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    r3 = r3 - 1;
    r3 = r4 * r3 + r1; /* mla.w r3, r4, r3, r1 */
    r2 = r2 - 1;
    r0 = r0 * r2 + r3; /* mla.w r0, r0, r2, r3 */
    return r0;
}
