/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 126 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827a958 — S605 CM4 image, flash 0x0827A958, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a958__0827a958.c.
 *
 * Original disassembly:
 *   ldr r2, [r0, #0xc]
 *   ldrb r3, [r0, #0x1f]
 *   ldrh r0, [r2, #0x16]
 *   orr.w r0, r0, r3, lsl #16
 *   orr.w r0, r0, #0x14000000
 *   b.w ext_08281070
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a958(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1f);
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r2 + 0x16);
    r0 = r0 | (r3 << 16);
    r0 = r0 | 0x14000000;
    return ext_08281070(r0, a1, a2, a3);
}
