/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * app_fn_08283310 — S865 CM4 image, flash 0x08283310, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08283310__08283310.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08282d4c
 *   bl ext_0829548c
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829548c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08283310(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08282d4c(a0, a1, a2, a3);

    return ext_0829548c(r0, a1, a2, a3);
}
