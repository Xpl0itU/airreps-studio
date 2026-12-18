/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082773e4 — S605 CM4 image, flash 0x082773E4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082773e4__082773e4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [r4, #0x10]
 *   cbz r1, .L82773fc_082773e4
 *   movs r2, #0
 *   movw.w r3, #0x1d7
 *   mov r0, r2
 *   bl ext_08280888
 *   movs r3, #0
 *   str r3, [r4, #0x10]
 *   .L82773fc_082773e4:
 *   pop {r4, pc}
 *   .word 0x14240f48  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280888(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082773e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r4 = 0x14240f48u;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10);
    if (r1 != 0) {
        uint32_t r2 = 0;
        uint32_t r3 = 0x1d7;
        r0 = r2;
        r0 = ext_08280888(r0, r1, r2, r3);
        r3 = 0;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = r3;
    }
    return r0;
}
