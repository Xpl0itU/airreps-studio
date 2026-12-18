/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081dd994 — S705 CM4 image, flash 0x081DD994, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081dd994__081dd994.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81dd9a0_081dd994
 *   bl ext_081de3fc
 *   movs r0, #0
 *   .L81dd99e_081dd994:
 *   pop {r3, pc}
 *   .L81dd9a0_081dd994:
 *   mov.w r0, #-1
 *   b .L81dd99e_081dd994
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de3fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dd994(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0xffffffffu;
    }
    (void)ext_081de3fc(a0, a1, a2, a3);
    return 0;
}
