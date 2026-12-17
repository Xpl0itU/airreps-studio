/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826226c — S605 CM4 image, flash 0x0826226C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826226c__0826226c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0xb
 *   ldr r0, [pc, #0x14]
 *   movs r1, #0
 *   bl ext_08264998
 *   ldr r2, [pc, #0x10]
 *   movs r3, #0
 *   strb r3, [r2]
 *   ldr r2, [pc, #0x10]
 *   strh r3, [r2]
 *   ldr r2, [pc, #0x10]
 *   strb r3, [r2]
 *   pop {r3, pc}
 *   .word 0x1423ffbe  @ pool +0x1c
 *   .word 0x1423ffab  @ pool +0x20
 *   .word 0x1423ffcc  @ pool +0x24
 *   .word 0x1423ffac  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826226c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_08264998(0x1423ffbeu, 0, 0xbu, a3);
    *(uint8_t *)(uintptr_t)0x1423ffab = 0;
    *(uint16_t *)(uintptr_t)0x1423ffcc = 0;
    *(uint8_t *)(uintptr_t)0x1423ffac = 0;
    return r0;
}
