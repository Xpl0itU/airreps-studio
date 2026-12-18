/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ce0cc — S605 CM4 image, flash 0x082CE0CC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ce0cc__082ce0cc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3]
 *   cbz r2, .L82ce0d6_082ce0cc
 *   subs r2, #1
 *   strb r2, [r3]
 *   .L82ce0d6_082ce0cc:
 *   ldrb r3, [r3]
 *   ldr r1, [pc, #0xc]
 *   movs r2, #1
 *   movs r0, #0
 *   b.w ext_081fde44
 *   .word 0x14242a66  @ pool +0x18
 *   .word 0x0605a51a  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ce0cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14242a66;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r2 = (uint8_t)(r2 - 1);
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    }
    r3 = *(uint8_t *)(uintptr_t)r3;
    a1 = 0x0605a51a;
    a2 = 1;
    a0 = 0;
    return ext_081fde44(a0, a1, a2, r3);
}
