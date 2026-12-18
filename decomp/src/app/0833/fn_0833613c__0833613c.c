/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833613c — S705 CM4 image, flash 0x0833613C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833613c__0833613c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L8336150_0833613c
 *   ldr r1, [pc, #0x10]
 *   movw.w r2, #0x712
 *   add.w r0, r1, #0x3a
 *   bl ext_08337f68
 *   .L8336150_0833613c:
 *   ldr r0, [r4, #0x38]
 *   pop {r4, pc}
 *   .word 0x0601639e  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08337f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833613c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 == 0) {
        uint32_t r1 = 0x0601639e;
        uint32_t r2 = 0x712;
        uint32_t r0 = r1 + 0x3a;
        (void)ext_08337f68(r0, r1, r2, a3);
    }
    return *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
}
