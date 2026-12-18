/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08286954 — S705 CM4 image, flash 0x08286954, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08286954__08286954.c.
 *
 * Original disassembly:
 *   strh.w r3, [sp, #0x4a]
 *   movs r3, #0xff
 *   strb.w r3, [sp, #0x48]
 *   ldrb r3, [r7, #8]
 *   str r5, [sp, #0x44]
 *   strb.w r3, [sp, #0x49]
 *   b ext_08286870
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08286870(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08286954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint16_t sp_4a;
    uint8_t sp_48;
    uint8_t sp_49;
    uint32_t sp_44;
    uint32_t r3 = a3;
    uint32_t r5;
    uint32_t r7;
    sp_4a = (uint16_t)r3;
    r3 = 0xff;
    sp_48 = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 8);
    sp_44 = r5;
    sp_49 = (uint8_t)r3;
    return ext_08286870(a0, a1, a2, r3);
}
