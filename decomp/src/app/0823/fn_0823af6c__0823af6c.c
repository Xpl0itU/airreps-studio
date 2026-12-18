/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823af6c — S705 CM4 image, flash 0x0823AF6C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823af6c__0823af6c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0x40
 *   mov r4, r0
 *   bl ext_0823bd80
 *   movs r1, #0x40
 *   adds r0, r4, r1
 *   bl ext_0823bd80
 *   movs r3, #0x40
 *   str.w r3, [r4, #0x80]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bd80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823af6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r1 = 0x40;
    r4 = r0;
    r0 = ext_0823bd80(r0, r1, r2, r3);
    r1 = 0x40;
    r0 = r4 + r1;
    r0 = ext_0823bd80(r0, r1, r2, r3);
    r3 = 0x40;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x80) = r3;
    return r0;
}
