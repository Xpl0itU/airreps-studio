/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * bt_sink_srv_hf_call_state_change — S705 CM4 image, flash 0x08211190, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08211190__08211190.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   movs r0, #1
 *   b.w ext_08211138
 *   .word 0x0833122c  @ pool +0x18
 *   .word 0x060755c9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08211138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t bt_sink_srv_hf_call_state_change(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3 = a3;
    r0 = 0x0833122c;
    r1 = 0x060755c9;
    r2 = 0;
    (void)ext_08302348(r0, r1, r2, r3);
    r0 = 1;
    return ext_08211138(r0, r1, r2, r3);
}
