/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082b7c0c — S705 CM4 image, flash 0x082B7C0C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b7c0c__082b7c0c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #2
 *   bl ext_082b7b18
 *   ldr r3, [pc, #8]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop {r3, pc}
 *   .word 0x142428e5  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7b18(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b7c0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 2;
    r0 = ext_082b7b18(r0, r1, a2, a3);
    uint32_t r3 = 0x142428e5u;
    uint32_t r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    return r0;
}
