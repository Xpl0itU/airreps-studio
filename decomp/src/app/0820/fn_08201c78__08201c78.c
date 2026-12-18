/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08201c78 — S605 CM4 image, flash 0x08201C78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08201c78__08201c78.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08305298
 *   bl ext_081fd5a4
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0x60
 *   movs r1, #0
 *   b.w ext_08264998
 *   .word 0x06061a1b  @ pool +0x20
 *   .word 0x08334b78  @ pool +0x24
 *   .word 0x14232278  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd5a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08201c78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x06061a1b;
    uint32_t r0 = 0x08334b78;
    uint32_t r2 = 0;
    r0 = ext_08305298(r0, r1, r2, a3);
    r0 = ext_081fd5a4(r0, r1, r2, a3);
    r0 = 0x14232278;
    r2 = 0x60;
    r1 = 0;
    return ext_08264998(r0, r1, r2, a3);
}
