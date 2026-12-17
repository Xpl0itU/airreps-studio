/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_083179c2 — S605 CM4 image, flash 0x083179C2, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_083179c2__083179c2.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   lsls r2, r0, #0x14
 *   cmp r3, #0xfd
 *   ldrh r1, [r0, r4]
 *   movs r2, #0xff
 *   ldrh r0, [r0, r4]
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083179c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r2 = r0 << 20;
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r2 = 0xff;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + r4);
    r0 = a0;
    (void)r1;
    (void)r2;
    (void)r3;
    return r0;
}
