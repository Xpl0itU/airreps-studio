/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835cf90 — S705 CM4 image, flash 0x0835CF90, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835cf90__0835cf90.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x14]
 *   movs r2, #1
 *   ldr.w r3, [r1, #0x2b8]
 *   lsl.w r0, r2, r0
 *   bic.w r3, r3, r0
 *   str.w r3, [r1, #0x2b8]
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cf90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x04025b98 + 0x2b8);
    uint32_t r0 = 1u << a0;
    r3 &= ~r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)0x04025b98 + 0x2b8) = r3;
    return r0;
}
