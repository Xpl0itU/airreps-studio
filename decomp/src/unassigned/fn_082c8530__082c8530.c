/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082c8530 — S705 CM4 image, flash 0x082C8530, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c8530__082c8530.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L82c853c_082c8530
 *   ldrb r3, [r3]
 *   cmp r3, r2
 *   it eq
 *   strbeq r1, [r0, #4]
 *   .L82c853c_082c8530:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c8530(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    if (r3 == 0) {
        return a0;
    }
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == a2) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)a1;
    }
    return a0;
}
