/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08281168 — S605 CM4 image, flash 0x08281168, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08281168__08281168.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_08281070
 *   cbz r0, .L828117c_08281168
 *   ldr r3, [r0, #0x14]
 *   orrs r3, r4
 *   str r3, [r0, #0x14]
 *   movs r0, #0
 *   .L828117a_08281168:
 *   pop {r4, pc}
 *   .L828117c_08281168:
 *   ldr r0, [pc, #0]
 *   b .L828117a_08281168
 *   .word 0x04000002  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281168(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_08281070(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L828117c_08281168;
    }
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r3 = r3 | r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r3;
    r0 = 0;
L828117a_08281168:
    return r0;
L828117c_08281168:
    r0 = 0x04000002u;
    goto L828117a_08281168;
}
