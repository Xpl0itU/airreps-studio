/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Deviation adjudicated: the candidate's cosmetic header rendering is immaterial — the proof is full-span byte identity, and staging regenerates the header in programme format.
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * app_fn_0827bcec — S865 CM4 image, flash 0x0827BCEC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_0827bcec__0827bcec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   add.w r1, r0, #9
 *   movs r0, #0
 *   bl ext_08281af0
 *   adds r0, #9
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0827bcec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1 = a0 + 9;

    r0 = 0;
    r0 = ext_08281af0(r0, r1, a2, a3);
    r0 = r0 + 9;
    return r0;
}
