/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0822bd18 — S605 CM4 image, flash 0x0822BD18, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0822bd18__0822bd18.c.
 *
 * Original disassembly:
 *   ldr r2, [r0, #8]
 *   ldrh r1, [r0, #4]
 *   ldr r0, [r0]
 *   b.w ext_0822b9a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b9a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822bd18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    return ext_0822b9a0(r0, r1, r2, a3);
}
