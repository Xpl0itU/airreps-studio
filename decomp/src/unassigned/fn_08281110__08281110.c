/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08281110 — S605 CM4 image, flash 0x08281110, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08281110__08281110.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r0
 *   ldr r0, [pc, #8]
 *   bl ext_082802ca
 *   cbz r0, .L828111e_08281110
 *   ldr r0, [r0]
 *   .L828111e_08281110:
 *   pop {r3, pc}
 *   .word 0x142413b6  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082802ca(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = 0x142413b6u;
    r0 = ext_082802ca(r0, a1, r2, a3);
    if (r0 == 0) {
        goto L828111e_08281110;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0);
L828111e_08281110:
    return r0;
}
