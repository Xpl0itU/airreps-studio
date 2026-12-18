/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_push_ldrd_cmp_it__08235ca8 — S865 CM4 image, flash 0x08235CA8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08235ca8__08235ca8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r3, r4, [r0, #0xc]
 *   cmp r3, r4
 *   it lt
 *   ldrlt r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   subs r3, r3, r4
 *   add r4, r0
 *   str r4, [r1]
 *   str r3, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_push_ldrd_cmp_it__08235ca8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t base = a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0xc);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 0x10);
    uint32_t r0;

    if ((int32_t)r3 < (int32_t)r4) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 8);
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)base + 4);
    r3 = r3 - r4;
    r4 = r4 + r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r3;
    return r0;
}
