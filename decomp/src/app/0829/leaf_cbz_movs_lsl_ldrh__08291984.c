/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * leaf_cbz_movs_lsl_ldrh__08291984 — S865 CM4 image, flash 0x08291984, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08291984__08291984.c.
 *
 * Original disassembly:
 *   cbz r0, .L829199c_08291984
 *   movs r3, #1
 *   lsl.w r2, r3, r1
 *   ldrh r3, [r0, #0x24]
 *   add r1, r0
 *   bic.w r3, r3, r2
 *   strh r3, [r0, #0x24]
 *   movs r3, #0
 *   strb.w r3, [r1, #0x26]
 *   .L829199c_08291984:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_movs_lsl_ldrh__08291984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    uint32_t r1;

    if (a0 == 0) {
        goto L829199c_08291984;
    }
    r3 = 1;
    r2 = r3 << (a1 & 0xff); /* lsl.w r2, r3, r1 */
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    r1 = a1 + a0;
    r3 = r3 & ~r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = (uint16_t)r3;
    r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x26) = (uint8_t)r3;

L829199c_08291984:
    return a0;
}
