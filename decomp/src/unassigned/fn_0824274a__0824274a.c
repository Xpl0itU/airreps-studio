/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824274a — S605 CM4 image, flash 0x0824274A, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824274a__0824274a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825d294
 *   cmp r0, #1
 *   beq .L824275e_0824274a
 *   cmp r0, #2
 *   ite ne
 *   movne r0, #0x23
 *   moveq r0, #0x32
 *   .L824275c_0824274a:
 *   pop {r3, pc}
 *   .L824275e_0824274a:
 *   movs r0, #0x2d
 *   b .L824275c_0824274a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825d294(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824274a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_0825d294(a0, a1, a2, a3);
    if (r0 == 1) {
        r0 = 0x2d;
    } else if (r0 != 2) {
        r0 = 0x23;
    } else {
        r0 = 0x32;
    }
    return r0;
}
