/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d1214 — S605 CM4 image, flash 0x082D1214, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d1214__082d1214.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [r0, #0xc]
 *   mov r4, r0
 *   cbnz r3, .L82d1228_082d1214
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movw.w r2, #0x397
 *   bl ext_082661ac
 *   .L82d1228_082d1214:
 *   movs r3, #0
 *   ldr r0, [r4, #0xc]
 *   str r3, [r4, #0xc]
 *   pop {r4, pc}
 *   .word 0x0832c548  @ pool +0x1c
 *   .word 0x0832a699  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d1214(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r4 = a0;
    if (r3 == 0) {
        uint32_t r1 = (uint32_t)(uintptr_t)0x0832c548u;
        uint32_t r0 = (uint32_t)(uintptr_t)0x0832a699u;
        uint32_t r2 = 0x397;
        (void)ext_082661ac(r0, r1, r2, r3);
    }
    r3 = 0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = r3;
    return r0;
}
