/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835f8c4 — S605 CM4 image, flash 0x0835F8C4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835f8c4__0835f8c4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r1, [pc, #0x1c]
 *   ldr.w r2, [r3, #0x908]
 *   orr.w r2, r2, #8
 *   str.w r2, [r3, #0x908]
 *   movs r2, #1
 *   ldr.w r3, [r3, #0x908]
 *   mov r0, r2
 *   b.w ext_0836244c
 *   .word 0xb0010000  @ pool +0x1c
 *   .word 0x060d3c82  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0836244c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835f8c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r1 = 0x060d3c82u;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908);
    r2 = r2 | 8u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908) = r2;
    r2 = 1u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908);
    uint32_t r0 = r2;
    return ext_0836244c(r0, r1, r2, r3);
}
