/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829d8d6 — S705 CM4 image, flash 0x0829D8D6, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829d8d6__0829d8d6.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r4, r0
 *   ldrb.w r0, [r3, #-0x3]
 *   bl ext_082ccd28
 *   mov r0, r4
 *   movs r2, #0x1a
 *   movs r1, #0x3a
 *   bl ext_0829cef2
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829cef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ccd28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829d8d6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    r3 = r3 + a0;
    uint32_t r4 = a0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 0x3);
    r0 = ext_082ccd28(r0, a1, a2, a3);
    r0 = r4;
    uint32_t r2 = 0x1a;
    uint32_t r1 = 0x3a;
    r0 = ext_0829cef2(r0, r1, r2, r3);
    return 0;
}
