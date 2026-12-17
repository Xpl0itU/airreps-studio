/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082de55c — S605 CM4 image, flash 0x082DE55C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082de55c__082de55c.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrb.w r3, [r3, #0x154]
 *   cbz r3, .L82de56e_082de55c
 *   str r0, [sp, #4]
 *   bl ext_082de1cc
 *   ldr r0, [sp, #4]
 *   .L82de56e_082de55c:
 *   movs r1, #0
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_083054f8
 *   .word 0x04025b98  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082de1cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083054f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082de55c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0x04025b98u;
    uint32_t sp4 = 0;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x154);
    if (r3 != 0) {
        sp4 = r0;
        (void)ext_082de1cc(r0, r1, r2, r3);
        r0 = sp4;
    }
    r1 = 0;
    return ext_083054f8(r0, r1, r2, r3);
}
