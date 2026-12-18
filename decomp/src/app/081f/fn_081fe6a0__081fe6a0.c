/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe6a0 — S605 CM4 image, flash 0x081FE6A0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe6a0__081fe6a0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08305298
 *   ldr r2, [pc, #0x14]
 *   ldrb r3, [r2]
 *   lsls r1, r3, #0x19
 *   itt mi
 *   bicmi.w r3, r3, #0x40
 *   strbmi r3, [r2]
 *   pop {r3, pc}
 *   .word 0x0605e51b  @ pool +0x1c
 *   .word 0x08334b78  @ pool +0x20
 *   .word 0x142321fc  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe6a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0605e51b;
    uint32_t r0 = 0x08334b78;
    uint32_t r2 = 0;
    r0 = ext_08305298(r0, r1, r2, a3);
    r2 = 0x142321fc;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r1 = r3 << 0x19;
    if ((int32_t)r1 < 0) {
        r3 = r3 & ~0x40u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r2) = (uint8_t)r3;
    }
    return r0;
}
