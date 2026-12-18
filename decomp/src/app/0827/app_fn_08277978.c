/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08277978 — S865 CM4 image, flash 0x08277978, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08277978__08277978.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0]
 *   bx lr
 *   .word 0x1424152c  @ pool +0x4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t app_fn_08277978(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 0x1424152cu;
}
