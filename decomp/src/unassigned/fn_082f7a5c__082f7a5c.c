/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082f7a5c — S605 CM4 image, flash 0x082F7A5C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082f7a5c__082f7a5c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r0, [r3]
 *   cbz r0, .L82f7a6c_082f7a5c
 *   movs r3, #0
 *   mov r2, r3
 *   mov r1, r3
 *   b.w ext_083053e8
 *   .L82f7a6c_082f7a5c:
 *   bx lr
 *   .word 0x14246e30  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083053e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f7a5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r3 = 0x14246e30u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0)
        return r0;
    r3 = 0;
    r2 = r3;
    r1 = r3;
    return ext_083053e8(r0, r1, r2, r3);
}
