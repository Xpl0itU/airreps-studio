/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835bc78 — S705 CM4 image, flash 0x0835BC78, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835bc78__0835bc78.c.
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
 *   b.w ext_0835e6f0
 *   .word 0xb0010000  @ pool +0x1c
 *   .word 0x060d1a54  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835bc78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = 0x060d1a54, r2, r3 = 0xb0010000;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908);
    r2 = r2 | 8;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908) = r2;
    r2 = 1;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x908);
    r0 = r2;
    return ext_0835e6f0(r0, r1, r2, r3);
}
