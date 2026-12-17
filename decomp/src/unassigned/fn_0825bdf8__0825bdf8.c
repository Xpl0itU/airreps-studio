/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825bdf8 — S605 CM4 image, flash 0x0825BDF8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825bdf8__0825bdf8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   bl ext_0825bb00
 *   pop.w {r3, lr}
 *   movw.w r0, #0x5dc
 *   b.w ext_0825bb28
 *   .word 0x1423ae11  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825bb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825bb28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825bdf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ae11;
    uint32_t r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3) = (uint8_t)r2;
    (void)ext_0825bb00(a0, a1, r2, r3);
    return ext_0825bb28(0x5dc, a1, r2, a3);
}
