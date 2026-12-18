/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_082832d0 — S865 CM4 image, flash 0x082832D0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082832d0__082832d0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldr r3, [r4]
 *   cbnz r3, .L82832de_082832d0
 *   bl ext_081fc620
 *   str r0, [r4]
 *   .L82832de_082832d0:
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_081fc626
 *   .word 0x142418c0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc626(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082832d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142418c0u; /* ldr r4, [pc, #0x14] — literal pool value */
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;

    if (r3 != 0) {
        goto L82832de_082832d0;
    }
    r3 = ext_081fc620(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r3;

L82832de_082832d0:
    return ext_081fc626(*(uint32_t *)(uintptr_t)r4, a1, a2, a3);
}
