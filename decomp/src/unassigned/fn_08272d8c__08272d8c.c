/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08272d8c — S705 CM4 image, flash 0x08272D8C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08272d8c__08272d8c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271a54
 *   cbz r0, .L8272d96_08272d8c
 *   ldrh r0, [r0, #4]
 *   .L8272d96_08272d8c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271a54(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08272d8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08271a54(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    }
    return r0;
}
