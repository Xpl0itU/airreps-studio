/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833c640 — S705 CM4 image, flash 0x0833C640, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833c640__0833c640.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L833c64e_0833c640
 *   bl ext_0833c5f4
 *   .L833c64a_0833c640:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .L833c64e_0833c640:
 *   bl ext_0835e690
 *   b .L833c64a_0833c640
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833c5f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e690(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833c640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 2)
        goto L833c64e_0833c640;
    (void)ext_0833c5f4(a0, a1, a2, a3);
L833c64a_0833c640:
    return 0;
L833c64e_0833c640:
    (void)ext_0835e690(a0, a1, a2, a3);
    goto L833c64a_0833c640;
}
