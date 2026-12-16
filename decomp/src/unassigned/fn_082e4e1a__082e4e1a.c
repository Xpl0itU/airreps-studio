/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082e4e1a — S705 CM4 image, flash 0x082E4E1A, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e4e1a__082e4e1a.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [r0, #0x14]
 *   ldr r0, [r0, #0x1c]
 *   bl ext_082e760c
 *   subs r0, r4, r0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e760c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e4e1a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    r0 = ext_082e760c(r0, a1, a2, a3);
    return r4 - r0;
}
