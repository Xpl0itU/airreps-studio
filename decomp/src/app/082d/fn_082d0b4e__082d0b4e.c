/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d0b4e — S705 CM4 image, flash 0x082D0B4E, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d0b4e__082d0b4e.c.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r3, r1
 *   mov r2, r0
 *   strb r2, [r3, #4]
 *   movs r2, #4
 *   strb r2, [r3, #6]
 *   movs r2, #0
 *   mov r0, r1
 *   strb r2, [r3, #7]
 *   movs r1, #6
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0b4e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    r3 = r3 + a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 6) = 4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = 0;
    return ext_082cd418(a1, 6, 0, a3);
}
