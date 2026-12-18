/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * bt_sink_srv_hf_call_state_change — S605 CM4 image, flash 0x08211CB0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08211cb0__08211cb0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08305298
 *   pop.w {r3, lr}
 *   movs r0, #1
 *   b.w ext_08211c58
 *   .word 0x083353c8  @ pool +0x18
 *   .word 0x06075dac  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08211c58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t bt_sink_srv_hf_call_state_change(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08305298(0x083353c8u, 0x06075dacu, 0, a3);
    return ext_08211c58(1, 0x06075dacu, 0, a3);
}
