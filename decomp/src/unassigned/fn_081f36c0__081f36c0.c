/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f36c0 — S605 CM4 image, flash 0x081F36C0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f36c0__081f36c0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r1
 *   mov r4, r1
 *   movs r2, #2
 *   ldrh r1, [r0, #4]
 *   movs r0, #0x5b
 *   bl ext_081f4d20
 *   ldr r3, [pc, #8]
 *   strb r4, [r3]
 *   cbz r0, .L81f36da_081f36c0
 *   movs r3, #0xff
 *   strb r3, [r0]
 *   .L81f36da_081f36c0:
 *   pop {r4, pc}
 *   .word 0x14230cbc  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4d20(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f36c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r2 = 2;
    uint32_t r0 = ext_081f4d20(0x5b, r1, r2, a1);
    uint32_t r3 = 0x14230cbc;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)a1;
    if (r0 != 0) {
        r3 = 0xff;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    }
    return r0;
}
