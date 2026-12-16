/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833f3f0 — S705 CM4 image, flash 0x0833F3F0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833f3f0__0833f3f0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L833f402_0833f3f0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movw.w r2, #0x454
 *   bl ext_0835ebb0
 *   .L833f402_0833f3f0:
 *   ldrb r0, [r4, #8]
 *   pop {r4, pc}
 *   .word 0x08326813  @ pool +0x18
 *   .word 0x0832677d  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ebb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f3f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 == 0) {
        (void)ext_0835ebb0(0x0832677d, 0x08326813, 0x454, a3);
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 8);
}
