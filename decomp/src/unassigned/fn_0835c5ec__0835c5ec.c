/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835c5ec — S705 CM4 image, flash 0x0835C5EC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835c5ec__0835c5ec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0]
 *   mov r1, r0
 *   cbnz r3, .L835c604_0835c5ec
 *   movs r2, #5
 *   adds r1, #1
 *   bl ext_0835eab0
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   .L835c602_0835c5ec:
 *   pop {r3, pc}
 *   .L835c604_0835c5ec:
 *   movs r0, #0
 *   b .L835c602_0835c5ec
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835eab0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c5ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (uint32_t)*(uint8_t *)(uintptr_t)a0;
    uint32_t r1 = a0;
    if (r3 != 0) {
        return 0;
    }
    r1 = r1 + 1;
    {
        uint32_t v = ext_0835eab0(a0, r1, 5, a3);
        uint32_t c = 0;
        for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
            c++;
        }
        return c >> 5;
    }
}
