/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835a37e — S705 CM4 image, flash 0x0835A37E, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835a37e__0835a37e.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh r2, [r0]
 *   adds r4, r0, r2
 *   movs r5, #0xf
 *   strb r5, [r0, r2]
 *   strh r1, [r4, #2]
 *   pop {r4, r5}
 *   movs r1, #7
 *   b.w ext_08356fc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a37e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = *(uint16_t *)(uintptr_t)r0;
    uint32_t r4 = r0 + r2;
    uint32_t r5 = 0xf;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r5;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint16_t)r1;
    r1 = 7;
    return ext_08356fc8(r0, r1, r2, r3);
}
