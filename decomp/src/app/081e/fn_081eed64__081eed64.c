/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 33 seeded input cases (95 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081eed64 — S605 CM4 image, flash 0x081EED64, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081eed64__081eed64.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81eed7c_081eed64
 *   ldrb r2, [r0, #6]
 *   cbz r2, .L81eed74_081eed64
 *   subs r2, #1
 *   cmp r2, #2
 *   bls .L81eed7c_081eed64
 *   .L81eed72_081eed64:
 *   b .L81eed72_081eed64
 *   .L81eed74_081eed64:
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   bl ext_08305668
 *   .L81eed7c_081eed64:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060220f3  @ pool +0x1c
 *   .word 0x08335320  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305668(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eed64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
        if (r2 == 0) {
            uint32_t r1 = 0x060220f3;
            uint32_t r0 = 0x08335320;
            (void)ext_08305668(r0, r1, a2, a3);
        } else {
            r2 -= 1;
            if (r2 > 2) {
L81eed72_081eed64:
                goto L81eed72_081eed64;
            }
        }
    }
    return 0;
}
