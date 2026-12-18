/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833f198 — S705 CM4 image, flash 0x0833F198, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch-quarantine/fn_0833f198__0833f198.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, lr
 *   bl ext_0833f048
 *   cbz r0, .L833f1a6_0833f198
 *   str.w r4, [r0, #-0x8]
 *   .L833f1a6_0833f198:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f048(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f198(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = (uint32_t)(uintptr_t)__builtin_return_address(0);
    uint32_t r0 = ext_0833f048(a0, a1, a2, a3);
    if (r0 != 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0x8) = r4;
    }
    return r0;
}
