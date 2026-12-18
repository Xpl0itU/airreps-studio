/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083357e8 — S705 CM4 image, flash 0x083357E8, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083357e8__083357e8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08337054
 *   ldr r4, [r4, #0x38]
 *   bl ext_083370cc
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08337054(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083370cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083357e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r4 = a0;
    r0 = ext_08337054(r0, a1, a2, a3);
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
    r0 = ext_083370cc(r0, a1, a2, a3);
    uint32_t c = 0;
    if (r4 == 0) {
        c = 32;
    } else {
        uint32_t v = r4;
        while ((v & 0x80000000u) == 0) {
            c++;
            v <<= 1;
        }
    }
    return c >> 5;
}
