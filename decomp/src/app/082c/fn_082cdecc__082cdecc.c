/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082cdecc — S605 CM4 image, flash 0x082CDECC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cdecc__082cdecc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #2
 *   bl ext_082ad9d2
 *   cbz r0, .L82cdee2_082cdecc
 *   ldrh r3, [r0]
 *   movs r1, #2
 *   adds r2, r0, r3
 *   strb r1, [r0, r3]
 *   movs r3, #0x44
 *   strb r3, [r2, #1]
 *   .L82cdee2_082cdecc:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ad9d2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cdecc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 2;
    a0 = ext_082ad9d2(a0, a1, a2, a3);
    if (a0 != 0) {
        uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
        a1 = 2;
        uint32_t r2 = a0 + r3;
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3) = (uint8_t)a1;
        r3 = 0x44;
        *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1) = (uint8_t)r3;
    }
    return a0;
}
