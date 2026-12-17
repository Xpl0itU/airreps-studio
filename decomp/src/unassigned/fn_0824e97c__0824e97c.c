/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824e97c — S605 CM4 image, flash 0x0824E97C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824e97c__0824e97c.c.
 *
 * Original disassembly:
 *   cmp r0, #0x13
 *   mov r3, r1
 *   beq .L824e986_0824e97c
 *   cmp r0, #5
 *   bne .L824e990_0824e97c
 *   .L824e986_0824e97c:
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08305298
 *   .L824e990_0824e97c:
 *   bx lr
 *   .word 0x060acbad  @ pool +0x18
 *   .word 0x08334f30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e97c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0x13u || a0 == 5u) {
        uint32_t r3 = a1;
        uint32_t r1 = 0x060acbadu;
        uint32_t r0 = 0x08334f30u;
        uint32_t r2 = 1u;
        return ext_08305298(r0, r1, r2, r3);
    }
    return a0;
}
