/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835fdc8 — S605 CM4 image, flash 0x0835FDC8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835fdc8__0835fdc8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r2
 *   ldrh r2, [r1, #6]
 *   subs r0, r0, r2
 *   lsls r2, r0, #0x10
 *   bmi .L835fde2_0835fdc8
 *   movs r2, #5
 *   adds r1, #1
 *   mov r0, r3
 *   bl ext_0833e924
 *   movs r0, #1
 *   .L835fde0_0835fdc8:
 *   pop {r3, pc}
 *   .L835fde2_0835fdc8:
 *   movs r0, #0
 *   b .L835fde0_0835fdc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e924(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835fdc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r2 = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)a1 + 6);
    uint32_t r0 = a0 - r2;
    r2 = r0 << 16;
    if ((int32_t)r2 < 0) {
        return 0;
    }
    r2 = 5;
    uint32_t r1 = a1 + 1;
    r0 = r3;
    (void)ext_0833e924(r0, r1, r2, a3);
    return 1;
}
