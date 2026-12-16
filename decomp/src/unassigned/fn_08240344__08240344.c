/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 29 seeded input cases (99 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 29 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08240344 — S705 CM4 image, flash 0x08240344, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08240344__08240344.c.
 *
 * Original disassembly:
 *   push {r0, r1, r5, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbz r1, .L8240356_08240344
 *   movs r1, #0
 *   str r1, [sp]
 *   ldr r5, [r0, #0x10]
 *   movs r2, #7
 *   blx r5
 *   .L8240356_08240344:
 *   add sp, #8
 *   pop {r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08240344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp0 = 0;
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    uint32_t r1 = a1;
    if (r1 != 0) {
        r1 = 0;
        sp0 = r1;
        uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x10);
        uint32_t r2 = 7;
        r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
    }
    (void)sp0;
    return r0;
}
