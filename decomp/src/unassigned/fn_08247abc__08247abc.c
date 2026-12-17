/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08247abc — S605 CM4 image, flash 0x08247ABC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08247abc__08247abc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldrh r4, [r3]
 *   ldr r0, [pc, #0x18]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   subs r3, r4, #1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r4, pc}
 *   .word 0x1423a90c  @ pool +0x1c
 *   .word 0x060a5694  @ pool +0x20
 *   .word 0x08334f30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08247abc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r3;
    uint32_t r4;
    uint32_t carry;

    r3 = 0x1423a90c;
    r1 = 0x060a5694;
    r4 = *(uint16_t *)(uintptr_t)r3;
    r0 = 0x08334f30;
    r3 = r4;
    (void)ext_08305298(r0, r1, 1, r3);
    r3 = r4 - 1u;
    r0 = 0u - r3;
    carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}
