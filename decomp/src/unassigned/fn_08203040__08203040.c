/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08203040 — S705 CM4 image, flash 0x08203040, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08203040__08203040.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   strb r2, [r3]
 *   movs r2, #0
 *   b.w ext_08302348
 *   .word 0x142323c1  @ pool +0x10
 *   .word 0x06062a48  @ pool +0x14
 *   .word 0x083309f8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203040(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142323c1;
    uint32_t r1 = 0x06062a48;
    uint32_t r0 = 0x083309f8;
    uint32_t r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r2 = 0;
    return ext_08302348(r0, r1, r2, r3);
}
