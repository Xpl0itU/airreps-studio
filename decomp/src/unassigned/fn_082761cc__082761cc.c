/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082761cc — S605 CM4 image, flash 0x082761CC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082761cc__082761cc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x10]
 *   ldr.w r4, [r3, #0x18c]
 *   cbz r4, .L82761da_082761cc
 *   bl ext_0827618c
 *   .L82761da_082761cc:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14241014  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827618c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082761cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241014u;
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18c);
    if (r4 != 0) {
        (void)ext_0827618c(a0, a1, a2, r3);
    }
    return r4;
}
