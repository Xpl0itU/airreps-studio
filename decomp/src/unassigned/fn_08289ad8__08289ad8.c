/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08289ad8 — S705 CM4 image, flash 0x08289AD8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08289ad8__08289ad8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828a5dc
 *   cbnz r0, .L8289aee_08289ad8
 *   bl ext_0828a618
 *   cmp r0, #0
 *   ite eq
 *   moveq r0, #0xff
 *   movne r0, #0
 *   .L8289aec_08289ad8:
 *   pop {r3, pc}
 *   .L8289aee_08289ad8:
 *   movs r0, #1
 *   b .L8289aec_08289ad8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a5dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828a618(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289ad8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0828a5dc(a0, a1, a2, a3);
    if (r0 != 0)
        return 1;
    r0 = ext_0828a618(r0, a1, a2, a3);
    if (r0 == 0)
        r0 = 0xff;
    else
        r0 = 0;
    return r0;
}
