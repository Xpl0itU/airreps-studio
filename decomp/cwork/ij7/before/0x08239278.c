/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_movs_str_str__08239278 — S865 CM4 image, flash 0x08239278, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08239278__08239278.c.
 *
 * Original disassembly:
 *   cbz r0, .L8239282_08239278
 *   movs r0, #0
 *   str r0, [r1]
 *   str r0, [r2]
 *   bx lr
 *   .L8239282_08239278:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_movs_str_str__08239278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        goto L8239282_08239278;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = 0;
    return 0;

L8239282_08239278:
    return 0xffffffffu;
}
