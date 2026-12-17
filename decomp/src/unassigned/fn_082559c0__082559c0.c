/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082559c0 — S605 CM4 image, flash 0x082559C0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082559c0__082559c0.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   ldr r3, [pc, #0xc]
 *   movs r1, #0xe
 *   mov r0, r2
 *   strb r2, [r3, #8]
 *   b.w ext_082541b4
 *   .word 0x1423acd4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082541b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082559c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r2 = 0;
    r3 = 0x1423acd4;
    r1 = 0xe;
    r0 = r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r2;
    return ext_082541b4(r0, r1, r2, r3);
}
