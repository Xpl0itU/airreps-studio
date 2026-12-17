/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255728 — S605 CM4 image, flash 0x08255728, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255728__08255728.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r0, [r3]
 *   cbz r0, .L8255738_08255728
 *   ldr r3, [pc, #0x10]
 *   subs r0, #1
 *   movs r2, #0x1c
 *   mla.w r0, r2, r0, r3
 *   .L8255738_08255728:
 *   bx lr
 *   .word 0x1423ac84  @ pool +0x14
 *   .word 0x1423ab6c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08255728(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ac84;
    uint32_t r0 = *(uint8_t *)(uintptr_t)r3;
    if (r0 == 0) {
        return r0;
    }
    r3 = 0x1423ab6c;
    r0 = r0 - 1;
    uint32_t r2 = 0x1c;
    r0 = r2 * r0 + r3;
    return r0;
}
