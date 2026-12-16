/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0828ad80 — S705 CM4 image, flash 0x0828AD80, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828ad80__0828ad80.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   strb.w r2, [r0, #0x2a]
 *   b.w ext_082761f4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082761f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828ad80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2a) = 0;
    return ext_082761f4(a0, a1, 0, a3);
}
