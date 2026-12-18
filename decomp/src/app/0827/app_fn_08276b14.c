/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_08276b14 — S865 CM4 image, flash 0x08276B14, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08276b14__08276b14.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082757dc
 *   cbz r0, .L8276b1e_08276b14
 *   ldrh r0, [r0, #4]
 *   .L8276b1e_08276b14:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08276b14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082757dc(a0, a1, a2, a3);

    if (r0 == 0) {
        goto L8276b1e_08276b14;
    }
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);

L8276b1e_08276b14:
    return r0;
}
