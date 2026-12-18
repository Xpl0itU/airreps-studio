/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824e7ec — S705 CM4 image, flash 0x0824E7EC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824e7ec__0824e7ec.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   sub sp, #0xb8
 *   mov r4, r0
 *   mov r0, sp
 *   bl ext_0823c980
 *   ldrh.w r0, [sp, #0xa]
 *   cmp r0, r4
 *   ite ge
 *   movge r0, #2
 *   movlt r0, #1
 *   add sp, #0xb8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823c980(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e7ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t sp[0xb8];
    uint32_t r4 = a0;
    (void)ext_0823c980((uint32_t)(uintptr_t)sp, a1, a2, a3);
    uint32_t r0 = *(uint16_t *)(sp + 0xa);
    if ((int32_t)r0 >= (int32_t)r4) {
        return 2;
    } else {
        return 1;
    }
}
