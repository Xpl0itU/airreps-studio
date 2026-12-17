/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835fdb0 — S605 CM4 image, flash 0x0835FDB0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835fdb0__0835fdb0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0, #0x1c]
 *   bl ext_083623bc
 *   ldr r0, [r4, #0x18]
 *   bl ext_083435f4
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x18]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083435f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083623bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835fdb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c);
    r0 = ext_083623bc(r0, a1, a2, a3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x18);
    r0 = ext_083435f4(r0, a1, a2, a3);
    uint32_t r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x18) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r3;
    return r0;
}
