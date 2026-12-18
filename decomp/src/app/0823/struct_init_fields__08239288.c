/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * struct_init_fields__08239288 — S865 CM4 image, flash 0x08239288, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08239288__08239288.c.
 *
 * Original disassembly:
 *   cbz r0, .L8239296_08239288
 *   movs r3, #0
 *   strb.w r3, [r0, #0x34]
 *   str r3, [r0, #0x3c]
 *   mov r0, r3
 *   bx lr
 *   .L8239296_08239288:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t struct_init_fields__08239288(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L8239296_08239288;
    }
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x34) = (uint8_t)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x3c) = r3;
    return r3;
L8239296_08239288:
    return 0xffffffffu;
}
