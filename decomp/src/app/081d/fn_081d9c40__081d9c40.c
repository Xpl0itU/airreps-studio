/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d9c40 — S605 CM4 image, flash 0x081D9C40, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9c40__081d9c40.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   str r2, [r0, #8]
 *   strb r2, [r0, #0x18]
 *   b.w ext_081d9c24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9c24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint8_t)r2;
    return ext_081d9c24(a0, a1, r2, a3);
}
