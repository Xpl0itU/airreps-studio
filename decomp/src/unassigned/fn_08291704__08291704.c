/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08291704 — S705 CM4 image, flash 0x08291704, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08291704__08291704.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0x14
 *   movs r1, #0
 *   ldr r0, [pc, #0x14]
 *   bl ext_08262838
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_081fc2f0
 *   .word 0x14241458  @ pool +0x1c
 *   .word 0x06030f27  @ pool +0x20
 *   .word 0x083261e0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08291704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08262838(0x14241458, 0, 0x14, a3);
    return ext_081fc2f0(0x083261e0, 0x06030f27, 0, a3);
}
