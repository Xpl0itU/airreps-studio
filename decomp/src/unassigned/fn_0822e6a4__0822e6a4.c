/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0822e6a4 — S705 CM4 image, flash 0x0822E6A4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0822e6a4__0822e6a4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #9
 *   bl ext_0823c744
 *   cbnz r0, .L822e6b6_0822e6a4
 *   .L822e6ae_0822e6a4:
 *   pop.w {r3, lr}
 *   b.w ext_081d0f3e
 *   .L822e6b6_0822e6a4:
 *   movs r0, #1
 *   b .L822e6ae_0822e6a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c744(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822e6a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 9;
    r0 = ext_0823c744(r0, a1, a2, a3);
    if (r0 != 0)
        goto L822e6b6_0822e6a4;
L822e6ae_0822e6a4:
    return ext_081d0f3e(r0, a1, a2, a3);
L822e6b6_0822e6a4:
    r0 = 1;
    goto L822e6ae_0822e6a4;
}
