/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08339984 — S605 CM4 image, flash 0x08339984, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08339984__08339984.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0833b1f0
 *   ldr r4, [r4, #0x38]
 *   bl ext_0833b268
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833b1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833b268(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08339984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0833b1f0(a0, a1, a2, a3);
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
    r0 = ext_0833b268(r0, a1, a2, a3);
    uint32_t clz = 0;
    uint32_t v = r4;
    if (v == 0) {
        clz = 32;
    } else {
        uint32_t mask = 0x80000000u;
        while ((v & mask) == 0) {
            clz++;
            mask >>= 1;
        }
    }
    r0 = clz >> 5;
    return r0;
}
