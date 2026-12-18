/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d9c3c — S705 CM4 image, flash 0x081D9C3C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9c3c__081d9c3c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   str r2, [r0, #8]
 *   strb r2, [r0, #0x18]
 *   b.w ext_081d9c20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9c20(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9c3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18) = (uint8_t)r2;
    return ext_081d9c20(r0, r1, r2, r3);
}
