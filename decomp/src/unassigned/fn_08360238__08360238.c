/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08360238 — S605 CM4 image, flash 0x08360238, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08360238__08360238.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0]
 *   mov r1, r0
 *   cbnz r3, .L8360250_08360238
 *   movs r2, #5
 *   adds r1, #1
 *   bl ext_0836264c
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   .L836024e_08360238:
 *   pop {r3, pc}
 *   .L8360250_08360238:
 *   movs r0, #0
 *   b .L836024e_08360238
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0836264c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08360238(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    uint32_t r1 = a0;
    if (r3 != 0) {
        return 0;
    }
    uint32_t r2 = 5;
    r1 = a0 + 1;
    uint32_t r0 = ext_0836264c(a0, r1, r2, r3);
    uint32_t v = r0;
    uint32_t c = 0;
    while (c < 32 && (v & 0x80000000u) == 0u) {
        v <<= 1;
        c++;
    }
    r0 = c >> 5;
    return r0;
}
