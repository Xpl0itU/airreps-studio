/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826346c — S705 CM4 image, flash 0x0826346C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826346c__0826346c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0xff
 *   str r2, [r3]
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bx lr
 *   .word 0x14240038  @ pool +0x10
 *   .word 0x14240048  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826346c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14240038u;
    uint32_t r2 = 0xff;
    *(uint32_t *)(uintptr_t)r3 = r2;
    r3 = 0x14240048u;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return a0;
}
