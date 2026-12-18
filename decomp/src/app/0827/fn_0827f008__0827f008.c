/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827f008 — S705 CM4 image, flash 0x0827F008, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827f008__0827f008.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_0827ef10
 *   cbz r0, .L827f01c_0827f008
 *   ldr r3, [r0, #0x14]
 *   orrs r3, r4
 *   str r3, [r0, #0x14]
 *   movs r0, #0
 *   .L827f01a_0827f008:
 *   pop {r4, pc}
 *   .L827f01c_0827f008:
 *   ldr r0, [pc, #0]
 *   b .L827f01a_0827f008
 *   .word 0x04000002  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f008(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0827ef10(a0, a1, a2, a3);
    uint32_t r3;
    if (r0 == 0) {
        return 0x04000002u;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r3 = r3 | r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r3;
    return 0;
}
