/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08245e20 — S605 CM4 image, flash 0x08245E20, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08245e20__08245e20.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_08245df0
 *   cmp r0, #0
 *   ite eq
 *   moveq r4, #2
 *   movne r4, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060a3978  @ pool +0x20
 *   .word 0x08334f30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08245df0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08245e20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r3;
    uint32_t r4;

    r0 = ext_08245df0(a0, a1, a2, a3);
    if (r0 == 0) {
        r4 = 2;
    } else {
        r4 = 0;
    }
    r1 = 0x060a3978;
    r0 = 0x08334f30;
    r3 = r4;
    (void)ext_08305298(r0, r1, 1, r3);
    return r4;
}
