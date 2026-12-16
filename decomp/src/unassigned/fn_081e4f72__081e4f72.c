/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e4f72 — S705 CM4 image, flash 0x081E4F72, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4f72__081e4f72.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0
 *   bl ext_08300f68
 *   subs r0, #4
 *   it ne
 *   movne.w r0, #-1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08300f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f72(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08300f68(0, a1, a2, a3);
    r0 = r0 - 4u;
    if (r0 != 0) {
        r0 = 0xffffffffu;
    }
    return r0;
}
