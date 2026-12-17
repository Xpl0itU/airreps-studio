/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0829f784 — S605 CM4 image, flash 0x0829F784, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0829f784__0829f784.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r0, r2
 *   bl ext_081fde44
 *   mov r0, r4
 *   bl ext_08305558
 *   movs r0, #0
 *   pop {r4, pc}
 *   .word 0x060c5db9  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829f784(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x060c5db9;
    uint32_t r4 = a0;
    uint32_t r0 = r2;
    (void)ext_081fde44(r0, r1, r2, a3);
    r0 = r4;
    (void)ext_08305558(r0, r1, r2, a3);
    return 0;
}
