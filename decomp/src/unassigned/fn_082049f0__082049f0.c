/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082049f0 — S605 CM4 image, flash 0x082049F0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082049f0__082049f0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08305298
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #8
 *   movs r1, #0xff
 *   b.w ext_0820ccfc
 *   .word 0x06064020  @ pool +0x1c
 *   .word 0x08334b94  @ pool +0x20
 *   .word 0x14232820  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820ccfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082049f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = 0x06064020;
    r0 = 0x08334b94;
    r2 = 0;
    (void)ext_08305298(r0, r1, r2, r3);
    r0 = 0x14232820;
    r2 = 8;
    r1 = 0xff;
    return ext_0820ccfc(r0, r1, r2, r3);
}
