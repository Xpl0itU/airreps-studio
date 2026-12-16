/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082c02d8 — S705 CM4 image, flash 0x082C02D8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c02d8__082c02d8.c.
 *
 * Original disassembly:
 *   ldrh r2, [r1]
 *   orn.w r0, r0, #1
 *   strb r0, [r2, r1]
 *   ldrh r2, [r1]
 *   add r2, r1
 *   mov r3, r1
 *   movs r1, #0x1b
 *   strb r1, [r2, #1]
 *   mov r0, r3
 *   movs r1, #1
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c02d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r0 = r0 | ~1u;
    *(uint8_t *)(uintptr_t)(r2 + r1) = (uint8_t)r0;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r2 = r2 + r1;
    r3 = r1;
    r1 = 0x1b;
    *(uint8_t *)(uintptr_t)(r2 + 1) = (uint8_t)r1;
    r0 = r3;
    r1 = 1;
    return ext_082cd418(r0, r1, r2, r3);
}
