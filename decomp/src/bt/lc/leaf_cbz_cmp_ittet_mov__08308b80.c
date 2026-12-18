/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_cmp_ittet_mov__08308b80 — S865 CM4 image, flash 0x08308B80, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08308b80__08308b80.c.
 *
 * Original disassembly:
 *   cbz r1, .L8308b96_08308b80
 *   cmp r2, #0xff
 *   ittet hi
 *   movhi r3, #0x8a
 *   strhi r3, [r0]
 *   strbls r2, [r1]
 *   movhi.w r0, #-1
 *   it ls
 *   movls r0, #1
 *   bx lr
 *   .L8308b96_08308b80:
 *   mov r0, r1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_cmp_ittet_mov__08308b80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3;

    if (a1 == 0) {
        goto L8308b96_08308b80;
    }
    if (a2 > 0xff) {
        /* ittet hi */
        r3 = 0x8a;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = r3;
        r0 = 0xffffffffu;
    } else {
        /* strbls r2, [r1] */
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)a2;
        r0 = 1;
    }
    return r0;

L8308b96_08308b80:
    return a1;
}
