/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835dc88 — S605 CM4 image, flash 0x0835DC88, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835dc88__0835dc88.c.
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
 *   b.w ext_0835ac14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ac14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835dc88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r1;
    r2 = 0xc;
    r1 = 0xff;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 9) = (uint8_t)r1;
    r1 = 2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xa) = (uint8_t)r1;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0) = (uint16_t)r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = (uint8_t)r1;
    r1 = 7;
    return ext_0835ac14(a0, r1, r2, a3);
}
