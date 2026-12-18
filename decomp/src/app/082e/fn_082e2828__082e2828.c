/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e2828 — S705 CM4 image, flash 0x082E2828, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e2828__082e2828.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   beq .L82e283c_082e2828
 *   cmp r0, #1
 *   bls .L82e2840_082e2828
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0
 *   movs r0, #2
 *   bl ext_081fd324
 *   .L82e283c_082e2828:
 *   movs r0, #0
 *   .L82e283e_082e2828:
 *   pop {r3, pc}
 *   .L82e2840_082e2828:
 *   movs r0, #0x2c
 *   b .L82e283e_082e2828
 *   .word 0x060560a3  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e2828(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        return 0;
    }
    if (a0 <= 1) {
        return 0x2c;
    }
    uint32_t r1 = 0x060560a3;
    uint32_t r2 = 0;
    uint32_t r0 = 2;
    (void)ext_081fd324(r0, r1, r2, a3);
    return 0;
}
