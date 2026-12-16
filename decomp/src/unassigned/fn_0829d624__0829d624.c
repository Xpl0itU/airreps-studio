/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829d624 — S705 CM4 image, flash 0x0829D624, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829d624__0829d624.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r0, r2
 *   bl ext_081fd324
 *   mov r0, r4
 *   bl ext_08301ba8
 *   movs r0, #0
 *   pop {r4, pc}
 *   .word 0x060c3b8b  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829d624(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x060c3b8b;
    uint32_t r4 = a0;
    uint32_t r0 = r2;
    r0 = ext_081fd324(r0, r1, r2, a3);
    r0 = ext_08301ba8(r4, r1, r2, a3);
    return 0;
}
