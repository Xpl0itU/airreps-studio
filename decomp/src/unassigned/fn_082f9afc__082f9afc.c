/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082f9afc — S705 CM4 image, flash 0x082F9AFC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082f9afc__082f9afc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   bl ext_082f5468
 *   ldr r3, [pc, #0x10]
 *   ldrh r0, [r3, #4]
 *   str r0, [sp, #4]
 *   bl ext_082f5490
 *   ldr r0, [sp, #4]
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   b.w ext_082f8cc8
 *   .word 0x14246bc0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f5468(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f5490(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f8cc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9afc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stack[3] = {0, 0, 0};
    (void)ext_082f5468(a0, a1, a2, a3);
    uint32_t r3 = 0x14246bc0;
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)0x14246bc0 + 4);
    stack[1] = r0;
    (void)ext_082f5490(r0, a1, a2, r3);
    r0 = stack[1];
    return r0;
    return ext_082f8cc8(r0, a1, a2, r3);
}
