/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082cd0a0 — S705 CM4 image, flash 0x082CD0A0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cd0a0__082cd0a0.c.
 *
 * Original disassembly:
 *   ldrh r3, [r2]
 *   add r3, r2
 *   strb.w r1, [r3, #-0x7]
 *   mov r1, r2
 *   b.w ext_08301698
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301698(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cd0a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1, r2, r3;
    r1 = a1;
    r2 = a2;
    r3 = *(uint16_t *)(uintptr_t)r2;
    r3 = r3 + r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 0x7) = (uint8_t)r1;
    r1 = r2;
    return ext_08301698(a0, r1, r2, r3);
}
