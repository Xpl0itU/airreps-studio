/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826c924 — S605 CM4 image, flash 0x0826C924, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826c924__0826c924.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0826ed74
 *   cbnz r0, .L826c932_0826c924
 *   .L826c92e_0826c924:
 *   movs r0, #0
 *   .L826c930_0826c924:
 *   pop {r4, pc}
 *   .L826c932_0826c924:
 *   mov r0, r4
 *   bl ext_0826ed08
 *   cmp r0, #0
 *   beq .L826c92e_0826c924
 *   adds r0, #0x44
 *   b .L826c930_0826c924
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826ed08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ed74(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826c924(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r4;

    r4 = a0;
    r0 = a0;
    r0 = ext_0826ed74(r0, a1, a2, a3);
    if (r0 != 0) {
        goto L826c932_0826c924;
    }
L826c92e_0826c924:
    r0 = 0;
    goto L826c930_0826c924;
L826c930_0826c924:
    return r0;
L826c932_0826c924:
    r0 = ext_0826ed08(r4, a1, a2, a3);
    if (r0 == 0) {
        goto L826c92e_0826c924;
    }
    r0 += 0x44u;
    goto L826c930_0826c924;
}
