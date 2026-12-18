/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_082786d0 — S865 CM4 image, flash 0x082786D0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082786d0__082786d0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr.w r3, [r3, #0x1b0]
 *   ldrb r2, [r3, #1]
 *   b.w ext_08277e78
 *   .word 0x14241518  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277e78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_082786d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241518u; /* ldr r3, [pc, #8] — literal pool value */
    uint32_t r2;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1b0);
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_08277e78(a0, a1, r2, r3);
}
