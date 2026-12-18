/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * leaf_cmn_b_cmp_b__082b9878 — S865 CM4 image, flash 0x082B9878, 26 bytes.
 * Module: bt/dm2l/ll [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_082b9878__082b9878.c.
 *
 * Original disassembly:
 *   cmn.w r0, #0x1f
 *   blt .L82b9888_082b9878
 *   cmp r0, #0x1f
 *   bgt .L82b988e_082b9878
 *   lsls r0, r0, #1
 *   sxtb r0, r0
 *   bx lr
 *   .L82b9888_082b9878:
 *   mvn.w r0, #0x3e
 *   bx lr
 *   .L82b988e_082b9878:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cmn_b_cmp_b__082b9878(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if ((int32_t)(a0 + 0x1fu) < 0) {
        goto L82b9888_082b9878;
    }
    if ((int32_t)a0 > 0x1f) {
        goto L82b988e_082b9878;
    }
    r0 = a0 << 1;
    r0 = (uint32_t)(int32_t)(int8_t)(uint8_t)r0;
    return r0;
L82b9888_082b9878:
    r0 = ~0x3eu;
    return r0;
L82b988e_082b9878:
    r0 = 0x3f;
    return r0;
}
