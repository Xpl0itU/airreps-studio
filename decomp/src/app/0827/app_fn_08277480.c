/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * app_fn_08277480 — S865 CM4 image, flash 0x08277480, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_08277480__08277480.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   and.w r0, r0, #0x7c
 *   strb.w r0, [r3, #0x1c2]
 *   bx lr
 *   .word 0x14241518  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t app_fn_08277480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* ldr r3, [pc, #8] loads the literal-pool word at +0xc */
    uint32_t r3 = 0x14241518u;

    a0 = a0 & 0x7cu;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1c2) = (uint8_t)a0;
    return a0;
}
