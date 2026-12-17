/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255384 — S605 CM4 image, flash 0x08255384, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255384__08255384.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   movs r3, #0xb
 *   movs r1, #0
 *   .L825538a_08255384:
 *   subs r3, #1
 *   ands.w r3, r3, #0xff
 *   add.w r2, r2, #0x1c
 *   bne .L825539c_08255384
 *   ldr r2, [pc, #0x10]
 *   strb r3, [r2]
 *   bx lr
 *   .L825539c_08255384:
 *   strh.w r1, [r2, #-0x18]
 *   b .L825538a_08255384
 *   .word 0x1423ab6c  @ pool +0x20
 *   .word 0x1423ac84  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08255384(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1423ab6c;
    uint32_t r3 = 0xb;
    uint32_t r1 = 0;
    for (;;) {
        r3 = (r3 - 1) & 0xff;
        r2 += 0x1c;
        if (r3 == 0) {
            break;
        }
        *(uint16_t *)(uintptr_t)(r2 - 0x18) = (uint16_t)r1;
    }
    r2 = 0x1423ac84;
    *(uint8_t *)(uintptr_t)r2 = (uint8_t)r3;
    return a0;
}
