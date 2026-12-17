/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fdbbc — S605 CM4 image, flash 0x081FDBBC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdbbc__081fdbbc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb r4, [r0, #4]
 *   cmp r4, #0x20
 *   bne .L81fdbd0_081fdbbc
 *   ldrb r2, [r0, #0x10]
 *   ldr r1, [r0, #0xc]
 *   movs r3, #0
 *   mov r0, r4
 *   bl ext_081fdaac
 *   .L81fdbd0_081fdbbc:
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdaac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdbbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r4 == 0x20) {
        uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
        (void)ext_081fdaac(r4, r1, r2, 0);
    }
    return 0;
}
