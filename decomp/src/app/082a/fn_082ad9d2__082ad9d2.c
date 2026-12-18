/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ad9d2 — S605 CM4 image, flash 0x082AD9D2, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ad9d2__082ad9d2.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #2
 *   adds r0, #0xc
 *   bl ext_083050e8
 *   cbz r0, .L82ad9ea_082ad9d2
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   movs r2, #0
 *   movs r3, #0xe
 *   strb r3, [r0, #4]
 *   strb r2, [r0, #8]
 *   .L82ad9ea_082ad9d2:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ad9d2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_083050e8(a0 + 0xc, 2, a2, a3);
    if (r0 == 0)
        goto L82ad9ea_082ad9d2;
    *(uint16_t *)(uintptr_t)r0 = 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = 0xe;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8) = 0;
L82ad9ea_082ad9d2:
    return r0;
}
