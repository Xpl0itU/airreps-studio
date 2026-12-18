/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082357a0 — S705 CM4 image, flash 0x082357A0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082357a0__082357a0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   movs r4, #0
 *   mov.w r2, #0x100
 *   strh r2, [r3, #6]
 *   ldr r0, [r3]
 *   strb r4, [r3, #8]
 *   mov.w r2, #0x1c00
 *   mov r1, r4
 *   bl ext_08262838
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x142358ec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082357a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = 0x142358ec;
    uint32_t r2 = 0x100;
    *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint16_t)r2;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r4;
    r2 = 0x1c00;
    uint32_t r1 = r4;
    (void)ext_08262838(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}
