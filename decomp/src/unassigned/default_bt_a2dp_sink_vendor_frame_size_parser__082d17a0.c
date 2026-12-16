/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * default_bt_a2dp_sink_vendor_frame_size_parser — S705 CM4 image, flash 0x082D17A0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d17a0__082d17a0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   movs r2, #0
 *   movs r0, #1
 *   bl ext_081fd324
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0xa6
 *   bl ext_0826404c
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x08328db6  @ pool +0x1c
 *   .word 0x08328df9  @ pool +0x20
 *   .word 0x0832677d  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t default_bt_a2dp_sink_vendor_frame_size_parser(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_081fd324(1, 0x08328db6, 0, a3);
    (void)ext_0826404c(0x0832677d, 0x08328df9, 0xa6, a3);
    return 0;
}
