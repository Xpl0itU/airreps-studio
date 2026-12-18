/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e4960 — S705 CM4 image, flash 0x081E4960, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4960__081e4960.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   str r2, [r3]
 *   bl ext_08262e2c
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08302348
 *   .word 0x142306bc  @ pool +0x1c
 *   .word 0x06019c77  @ pool +0x20
 *   .word 0x08331248  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262e2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4960(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142306bcu;
    uint32_t r2 = 1;
    *(uint32_t *)(uintptr_t)r3 = r2;
    (void)ext_08262e2c(a0, a1, r2, r3);
    uint32_t r1 = 0x06019c77u;
    uint32_t r0 = 0x08331248u;
    r2 = 0;
    return ext_08302348(r0, r1, r2, a3);
}
