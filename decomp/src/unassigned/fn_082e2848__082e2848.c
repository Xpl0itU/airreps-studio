/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e2848 — S705 CM4 image, flash 0x082E2848, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e2848__082e2848.c.
 *
 * Original disassembly:
 *   cmp.w r0, #0x208
 *   push {r3, lr}
 *   mov r3, r0
 *   bls .L82e2860_082e2848
 *   movs r0, #2
 *   ldr r1, [pc, #0xc]
 *   movs r2, #1
 *   bl ext_081fd324
 *   movs r0, #0
 *   .L82e285e_082e2848:
 *   pop {r3, pc}
 *   .L82e2860_082e2848:
 *   ldr r0, [pc, #4]
 *   b .L82e285e_082e2848
 *   .word 0x060d244d  @ pool +0x1c
 *   .word 0x04290368  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e2848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    (void)r3;
    if (a0 <= 0x208) {
        return 0x04290368;
    }
    uint32_t r0 = 2;
    uint32_t r1 = 0x060d244d;
    uint32_t r2 = 1;
    (void)ext_081fd324(r0, r1, r2, a3);
    return 0;
}
