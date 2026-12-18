/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e3a18 — S705 CM4 image, flash 0x081E3A18, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e3a18__081e3a18.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   movs r2, #6
 *   str r1, [r0]
 *   strh r1, [r0, #4]
 *   add r0, r2
 *   b.w ext_0820c1dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e3a18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(uintptr_t)a0 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0;
    return ext_0820c1dc(a0 + 6, 0, 6, a3);
}
