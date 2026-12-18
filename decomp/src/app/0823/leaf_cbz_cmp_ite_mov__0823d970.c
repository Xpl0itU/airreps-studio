/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_cmp_ite_mov__0823d970 — S865 CM4 image, flash 0x0823D970, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0823d970__0823d970.c.
 *
 * Original disassembly:
 *   cbz r0, .L823d97c_0823d970
 *   cmp r0, #1
 *   ite ne
 *   movne r0, #0xff
 *   moveq r0, #4
 *   bx lr
 *   .L823d97c_0823d970:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_cmp_ite_mov__0823d970(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if (a0 == 0) {
        goto L823d97c_0823d970;
    }
    if (a0 != 1) {
        r0 = 0xff;
    } else {
        r0 = 4;
    }
    return r0;

L823d97c_0823d970:
    return 3;
}
