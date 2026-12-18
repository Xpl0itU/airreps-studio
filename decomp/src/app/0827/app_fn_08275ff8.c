/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08275ff8 — S865 CM4 image, flash 0x08275FF8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08275ff8__08275ff8.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r2, #0
 *   mov r4, r0
 *   mov r5, r1
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   bl ext_081fc2e4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08275f1c
 *   .word 0x0830f803  @ pool +0x1c
 *   .word 0x0604c2f1  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275f1c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08275ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = 0x0830f803u; /* ldr r0, [pc, #0x10] — literal pool value */
    uint32_t r1 = 0x0604c2f1u; /* ldr r1, [pc, #0x14] — literal pool value */

    (void)ext_081fc2e4(r0, r1, 0, a3);
    return ext_08275f1c(r4, r5, a2, a3);
}
