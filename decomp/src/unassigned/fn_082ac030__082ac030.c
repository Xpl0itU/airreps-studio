/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082ac030 — S705 CM4 image, flash 0x082AC030, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ac030__082ac030.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082ac700
 *   movs r3, #0
 *   strb r3, [r4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ac700(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ac030(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_082ac700(a0, a1, a2, a3);
    uint32_t r3 = 0;
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    return r0;
}
