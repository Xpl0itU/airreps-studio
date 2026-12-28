/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_08212e1c — S865 CM4 image, flash 0x08212E1C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08212e1c__08212e1c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08212ec4
 *   cbz r0, .L8212e26_08212e1c
 *   ldrh r0, [r0, #0x12]
 *   .L8212e26_08212e1c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08212e1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08212ec4(a0, a1, a2, a3);

    if (r0 == 0) {
        goto L8212e26_08212e1c;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x12);

L8212e26_08212e1c:
    return r0;
}
