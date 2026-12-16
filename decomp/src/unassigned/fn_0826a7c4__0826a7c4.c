/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826a7c4 — S705 CM4 image, flash 0x0826A7C4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826a7c4__0826a7c4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0826cc14
 *   cbnz r0, .L826a7d2_0826a7c4
 *   .L826a7ce_0826a7c4:
 *   movs r0, #0
 *   .L826a7d0_0826a7c4:
 *   pop {r4, pc}
 *   .L826a7d2_0826a7c4:
 *   mov r0, r4
 *   bl ext_0826cba8
 *   cmp r0, #0
 *   beq .L826a7ce_0826a7c4
 *   adds r0, #0x44
 *   b .L826a7d0_0826a7c4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826cba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826cc14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826a7c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0826cc14(a0, a1, a2, a3);

    if (r0 != 0) {
        r0 = ext_0826cba8(r4, a1, a2, a3);
        if (r0 == 0)
            return 0;
        r0 = r0 + 0x44;
    } else {
        return 0;
    }
    return r0;
}
