/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825df40 — S605 CM4 image, flash 0x0825DF40, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825df40__0825df40.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r2
 *   mov r4, r0
 *   cbz r0, .L825df54_0825df40
 *   ldr r0, [r0, #4]
 *   cbz r0, .L825df54_0825df40
 *   cbz r1, .L825df50_0825df40
 *   cbnz r2, .L825df56_0825df40
 *   .L825df50_0825df40:
 *   movs r3, #0
 *   strh r3, [r4]
 *   .L825df54_0825df40:
 *   pop {r3, r4, r5, pc}
 *   .L825df56_0825df40:
 *   bl ext_08305718
 *   strh r5, [r4]
 *   b .L825df54_0825df40
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825df40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    uint32_t r5;

    r5 = r2;
    r4 = r0;
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r0 == 0) {
        return r0;
    }
    if (r1 == 0) {
        r3 = 0;
        *(uint16_t *)(uintptr_t)r4 = (uint16_t)r3;
        return r0;
    }
    if (r2 == 0) {
        r3 = 0;
        *(uint16_t *)(uintptr_t)r4 = (uint16_t)r3;
        return r0;
    }
    r0 = ext_08305718(r0, r1, r2, r3);
    *(uint16_t *)(uintptr_t)r4 = (uint16_t)r5;
    return r0;
}
