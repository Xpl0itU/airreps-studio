/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08281038 — S705 CM4 image, flash 0x08281038, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08281038__08281038.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0827f548
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   strb.w r2, [r3, #0x134]
 *   bl ext_0827f564
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14241034  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281038(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0827f548(a0, a1, a2, a3);
    uint32_t r3 = 0x14241034;
    uint32_t r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x134) = (uint8_t)r2;
    (void)ext_0827f564(r0, a1, r2, r3);
    return 0;
}
