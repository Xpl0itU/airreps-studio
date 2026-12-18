/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828bc38 — S605 CM4 image, flash 0x0828BC38, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828bc38__0828bc38.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828c73c
 *   cbnz r0, .L828bc4e_0828bc38
 *   bl ext_0828c778
 *   cmp r0, #0
 *   ite eq
 *   moveq r0, #0xff
 *   movne r0, #0
 *   .L828bc4c_0828bc38:
 *   pop {r3, pc}
 *   .L828bc4e_0828bc38:
 *   movs r0, #1
 *   b .L828bc4c_0828bc38
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828c73c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c778(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828bc38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_0828c73c(r0, r1, r2, r3);
    if (r0 != 0) {
        goto L828bc4e_0828bc38;
    }
    r0 = ext_0828c778(r0, r1, r2, r3);
    if (r0 == 0) {
        r0 = 0xff;
    } else {
        r0 = 0;
    }
L828bc4c_0828bc38:
    return r0;
L828bc4e_0828bc38:
    r0 = 1;
    goto L828bc4c_0828bc38;
}
