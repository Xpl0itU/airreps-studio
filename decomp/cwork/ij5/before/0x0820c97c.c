/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_0820c97c — S865 CM4 image, flash 0x0820C97C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0820c97c__0820c97c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #1
 *   b.w ext_0820c858
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c858(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0820c97c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 1;

    return ext_0820c858(a0, r1, r2, a3);
}
