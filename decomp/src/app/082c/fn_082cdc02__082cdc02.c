/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cdc02 — S705 CM4 image, flash 0x082CDC02, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cdc02__082cdc02.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   add.w r2, r0, #8
 *   ldr r1, [r0, #4]
 *   mov r4, r0
 *   ldr r0, [r0, #0x14]
 *   bl ext_082cdb48
 *   movs r3, #0
 *   str r3, [r4, #0x14]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cdb48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cdc02(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3, r4;
    r2 = a0 + 8;
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r4 = a0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    r0 = ext_082cdb48(r0, r1, r2, a3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x14) = r3;
    return r0;
}
