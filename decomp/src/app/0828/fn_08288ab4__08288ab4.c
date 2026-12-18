/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08288ab4 — S605 CM4 image, flash 0x08288AB4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08288ab4__08288ab4.c.
 *
 * Original disassembly:
 *   strh.w r3, [sp, #0x4a]
 *   movs r3, #0xff
 *   strb.w r3, [sp, #0x48]
 *   ldrb r3, [r7, #8]
 *   str r5, [sp, #0x44]
 *   strb.w r3, [sp, #0x49]
 *   b ext_082889d0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082889d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08288ab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a3;
    uint32_t r5 = 0;
    uint32_t r7 = 0;
    uint32_t sp44;
    uint8_t sp48;
    uint8_t sp49;
    uint16_t sp4a;
    sp4a = (uint16_t)r3;
    r3 = 0xff;
    sp48 = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 8);
    sp44 = r5;
    sp49 = (uint8_t)r3;
    return ext_082889d0(a0, a1, a2, r3);
}
