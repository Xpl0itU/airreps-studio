/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08201b60 — S605 CM4 image, flash 0x08201B60, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08201b60__08201b60.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #1
 *   bl ext_081ff87c
 *   cbz r0, .L8201b72_08201b60
 *   ldr r0, [r0, #0x1c]
 *   ubfx.w r0, r0, #8, #1
 *   .L8201b72_08201b60:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff87c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08201b60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = 1;
    r0 = ext_081ff87c(r0, r1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x1c);
    r0 = (r0 >> 8) & 1u;
    return r0;
}
