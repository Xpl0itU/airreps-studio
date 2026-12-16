/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0821f958 — S705 CM4 image, flash 0x0821F958, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0821f958__0821f958.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   movs r1, #0
 *   pop.w {r3, lr}
 *   mov r0, r1
 *   b.w ext_0821f23c
 *   .word 0x06082da0  @ pool +0x18
 *   .word 0x08330a30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f23c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f958(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x06082da0;
    uint32_t r0 = 0x08330a30;
    uint32_t r2 = 0;
    (void)ext_08302348(r0, r1, r2, a3);
    return ext_0821f23c(0, 0, 0, a3);
}
