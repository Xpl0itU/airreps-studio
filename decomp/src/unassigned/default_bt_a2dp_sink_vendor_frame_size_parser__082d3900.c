/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * default_bt_a2dp_sink_vendor_frame_size_parser — S605 CM4 image, flash 0x082D3900, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d3900__082d3900.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   movs r2, #0
 *   movs r0, #1
 *   bl ext_081fde44
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0xa6
 *   bl ext_082661ac
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x0832ccd2  @ pool +0x1c
 *   .word 0x0832cd15  @ pool +0x20
 *   .word 0x0832a699  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t default_bt_a2dp_sink_vendor_frame_size_parser(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0832ccd2u;
    uint32_t r2 = 0;
    uint32_t r0 = 1;
    (void)ext_081fde44(r0, r1, r2, a3);
    r1 = 0x0832cd15u;
    r0 = 0x0832a699u;
    r2 = 0xa6;
    (void)ext_082661ac(r0, r1, r2, a3);
    r0 = 0;
    return r0;
}
