/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 31 seeded input cases (97 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 31 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08241c70 — S605 CM4 image, flash 0x08241C70, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08241c70__08241c70.c.
 *
 * Original disassembly:
 *   push {r0, r1, r5, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbz r1, .L8241c82_08241c70
 *   movs r1, #0
 *   str r1, [sp]
 *   ldr r5, [r0, #0x10]
 *   movs r2, #7
 *   blx r5
 *   .L8241c82_08241c70:
 *   add sp, #8
 *   pop {r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08241c70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    if (r1 == 0) {
        goto L8241c82_08241c70;
    }
    r1 = 0;
    uint32_t sp_slot = r1;
    (void)sp_slot;
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
    r2 = 7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
L8241c82_08241c70:
    return r0;
}
