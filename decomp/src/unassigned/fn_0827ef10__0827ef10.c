/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827ef10 — S705 CM4 image, flash 0x0827EF10, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827ef10__0827ef10.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   bl ext_0827e16a
 *   cbz r0, .L827ef20_0827ef10
 *   ldr r0, [r0]
 *   .L827ef20_0827ef10:
 *   pop {r3, pc}
 *   .word 0x0827edb9  @ pool +0x14
 *   .word 0x142413d6  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827ef10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r1 = 0x0827edb9u;
    uint32_t r0 = 0x142413d6u;
    (void)a1;
    (void)a2;
    r0 = ext_0827e16a(r0, r1, r2, a3);
    if (r0 != 0) {
        r0 = *(uint32_t *)(uintptr_t)r0;
    }
    return r0;
}
