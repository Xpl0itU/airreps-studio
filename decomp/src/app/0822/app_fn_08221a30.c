/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08221a30 — S865 CM4 image, flash 0x08221A30, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08221a30__08221a30.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0xc]
 *   movs r0, #2
 *   mov r1, r4
 *   bl ext_0821e638
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14234848  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e638(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08221a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234848u; /* ldr r4, [pc, #0xc] — literal pool value */

    (void)ext_0821e638(2, r4, a2, a3);
    return r4;
}
