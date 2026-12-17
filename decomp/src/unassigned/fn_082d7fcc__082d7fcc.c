/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d7fcc — S605 CM4 image, flash 0x082D7FCC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d7fcc__082d7fcc.c.
 *
 * Original disassembly:
 *   ands.w r0, r0, #1
 *   beq .L82d7fe2_082d7fcc
 *   ldr r3, [pc, #0x10]
 *   ldrb.w r0, [r3, #0x357]
 *   cbz r0, .L82d7fe2_082d7fcc
 *   subs r0, #1
 *   strb.w r0, [r3, #0x357]
 *   movs r0, #1
 *   .L82d7fe2_082d7fcc:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d7fcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 & 1u;
    if (r0 != 0) {
        uint32_t r3 = 0x04025b98u;
        uint32_t v = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357);
        if (v != 0) {
            v = v - 1u;
            *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x357) = (uint8_t)v;
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
    return r0;
}
