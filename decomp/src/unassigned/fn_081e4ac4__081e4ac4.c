/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e4ac4 — S705 CM4 image, flash 0x081E4AC4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4ac4__081e4ac4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   uxtb r0, r0
 *   bl ext_081e2b8c
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4ac4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081e2b8c(a0 & 0xffu, a1, a2, a3);
    uint32_t r0 = 0;
    if (v == 0) {
        r0 = 32;
    } else {
        while ((v & 0x80000000u) == 0) {
            r0++;
            v <<= 1;
        }
    }
    return r0 >> 5;
}
