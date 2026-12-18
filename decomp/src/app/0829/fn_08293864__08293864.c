/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08293864 — S605 CM4 image, flash 0x08293864, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08293864__08293864.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0x14
 *   movs r1, #0
 *   ldr r0, [pc, #0x14]
 *   bl ext_08264998
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_081fce10
 *   .word 0x14241438  @ pool +0x1c
 *   .word 0x0603170a  @ pool +0x20
 *   .word 0x0832a0fc  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fce10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08293864(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14u;
    uint32_t r1 = 0u;
    uint32_t r0 = 0x14241438u;
    (void)ext_08264998(r0, r1, r2, a3);
    r1 = 0x0603170au;
    r0 = 0x0832a0fcu;
    r2 = 0u;
    return ext_081fce10(r0, r1, r2, a3);
}
