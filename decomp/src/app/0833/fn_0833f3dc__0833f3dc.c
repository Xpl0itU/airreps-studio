/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833f3dc — S705 CM4 image, flash 0x0833F3DC, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch-quarantine/fn_0833f3dc__0833f3dc.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r1
 *   mov r5, lr
 *   movs r2, #1
 *   bl ext_0833f1a8
 *   str.w r5, [r4, #-0x8]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f1a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f3dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r5 = (uint32_t)(uintptr_t)__builtin_return_address(0);
    uint32_t r0 = ext_0833f1a8(a0, r4, 1, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 - 0x8) = r5;
    return r0;
}
