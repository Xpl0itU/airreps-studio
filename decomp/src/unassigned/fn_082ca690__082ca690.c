/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082ca690 — S605 CM4 image, flash 0x082CA690, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ca690__082ca690.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L82ca69c_082ca690
 *   ldrb r3, [r3]
 *   cmp r3, r2
 *   it eq
 *   strbeq r1, [r0, #4]
 *   .L82ca69c_082ca690:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ca690(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    if (r3 == 0)
        goto L82ca69c_082ca690;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == a2) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)a1;
    }
L82ca69c_082ca690:
    return a0;
}
