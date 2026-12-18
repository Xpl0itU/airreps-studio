/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08253724 — S705 CM4 image, flash 0x08253724, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253724__08253724.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08302348
 *   movs r2, #0
 *   mov r0, r2
 *   movs r1, #5
 *   bl ext_082527c0
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060b25b6  @ pool +0x1c
 *   .word 0x08330d40  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082527c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060b25b6;
    uint32_t r0 = 0x08330d40;
    uint32_t r2 = 0;
    (void)ext_08302348(r0, r1, r2, a3);
    r2 = 0;
    r0 = r2;
    r1 = 5;
    (void)ext_082527c0(r0, r1, r2, a3);
    return 0;
}
