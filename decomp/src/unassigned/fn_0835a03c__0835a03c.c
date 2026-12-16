/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835a03c — S705 CM4 image, flash 0x0835A03C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835a03c__0835a03c.c.
 *
 * Original disassembly:
 *   movs r2, #0xc
 *   movs r1, #0xff
 *   strb r1, [r0, #9]
 *   movs r1, #2
 *   strb r1, [r0, #0xa]
 *   strh r2, [r0]
 *   strb r1, [r0, r2]
 *   movs r1, #7
 *   b.w ext_08356fc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a03c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0xc;
    r1 = 0xff;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 9) = (uint8_t)r1;
    r1 = 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xa) = (uint8_t)r1;
    *(uint16_t *)(uintptr_t)r0 = (uint16_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r1;
    r1 = 7;
    return ext_08356fc8(r0, r1, r2, r3);
}
