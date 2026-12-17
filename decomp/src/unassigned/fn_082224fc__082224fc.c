/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082224fc — S605 CM4 image, flash 0x082224FC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082224fc__082224fc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0xc]
 *   movs r0, #1
 *   mov r1, r4
 *   bl ext_0821f138
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14234b56  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f138(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082224fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r4 = 0x14234b56u;
    r0 = 1;
    r0 = ext_0821f138(r0, r4, r2, r3);
    r0 = r4;
    return r0;
}
