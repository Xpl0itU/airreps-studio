/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 56 seeded input cases (72 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * fill_loop__08302b78 — S865 CM4 image, flash 0x08302B78, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08302b78__08302b78.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strd.w r3, r3, [r0, #8]
 *   strd.w r1, r2, [r0]
 *   mov r0, r3
 *   .L8302b84_08302b78:
 *   cmp r3, r2
 *   blt .L8302b8a_08302b78
 *   bx lr
 *   .L8302b8a_08302b78:
 *   str.w r0, [r1, r3, lsl #2]
 *   adds r3, #1
 *   b .L8302b84_08302b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fill_loop__08302b78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = a1;
    uint32_t r0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a2;
    r0 = r3;

L8302b84_08302b78:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L8302b8a_08302b78;
    }
    return r0;

L8302b8a_08302b78:
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + (r3 << 2)) = r0;
    r3 = r3 + 1;
    goto L8302b84_08302b78;
}
