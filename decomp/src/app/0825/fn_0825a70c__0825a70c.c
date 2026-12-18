/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825a70c — S705 CM4 image, flash 0x0825A70C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825a70c__0825a70c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3, #0x40]
 *   cmp r3, r0
 *   bne .L825a718_0825a70c
 *   b.w ext_0825a550
 *   .L825a718_0825a70c:
 *   bx lr
 *   .word 0x1423ae38  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825a550(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a70c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x1423ae38 + 0x40);
    if (r3 != a0) {
        return a0;
    }
    return ext_0825a550(a0, a1, a2, a3);
}
