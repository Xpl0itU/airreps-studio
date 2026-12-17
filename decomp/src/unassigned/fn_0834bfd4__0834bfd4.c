/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0834bfd4 — S605 CM4 image, flash 0x0834BFD4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0834bfd4__0834bfd4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08361e9c
 *   cbz r0, .L834bfe0_0834bfd4
 *   ldr.w r0, [r0, #0x164]
 *   .L834bfe0_0834bfd4:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08361e9c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834bfd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08361e9c(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x164);
    }
    return r0;
}
