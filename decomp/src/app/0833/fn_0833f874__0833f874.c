/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833f874 — S705 CM4 image, flash 0x0833F874, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833f874__0833f874.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   str.w r2, [r3, #0x66c]
 *   movs r2, #0
 *   ldr.w r0, [r3, #0x670]
 *   str.w r2, [r3, #0x66c]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833f874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    uint32_t r2 = 1;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x66c) = r2;
    r2 = 0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x670);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x66c) = r2;
    return r0;
}
