/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825bde4 — S705 CM4 image, flash 0x0825BDE4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825bde4__0825bde4.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r2
 *   mov r4, r0
 *   cbz r0, .L825bdf8_0825bde4
 *   ldr r0, [r0, #4]
 *   cbz r0, .L825bdf8_0825bde4
 *   cbz r1, .L825bdf4_0825bde4
 *   cbnz r2, .L825bdfa_0825bde4
 *   .L825bdf4_0825bde4:
 *   movs r3, #0
 *   strh r3, [r4]
 *   .L825bdf8_0825bde4:
 *   pop {r3, r4, r5, pc}
 *   .L825bdfa_0825bde4:
 *   bl ext_08301508
 *   strh r5, [r4]
 *   b .L825bdf8_0825bde4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825bde4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a2;
    uint32_t r4 = a0;
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r0 == 0) {
        return 0;
    }
    if (a1 == 0 || a2 == 0) {
        *(uint16_t *)(uintptr_t)r4 = 0;
        return r0;
    }
    r0 = ext_08301508(r0, a1, a2, a3);
    *(uint16_t *)(uintptr_t)r4 = (uint16_t)r5;
    return r0;
}
