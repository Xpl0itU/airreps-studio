/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824b9fc — S605 CM4 image, flash 0x0824B9FC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824b9fc__0824b9fc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_082fcd18
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0x10]
 *   bl ext_08305298
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 *   .word 0x060a94aa  @ pool +0x1c
 *   .word 0x08334f30  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fcd18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824b9fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082fcd18(a0, a1, a2, a3);
    uint32_t r1 = 0x060a94aau;
    uint32_t r4 = r0;
    uint32_t r3 = r0;
    uint32_t r2 = 1u;
    r0 = 0x08334f30u;
    r0 = ext_08305298(r0, r1, r2, r3);
    uint32_t v = r4;
    uint32_t clz = 0;
    if (v == 0u) {
        clz = 32u;
    } else {
        uint32_t mask = 0x80000000u;
        while ((v & mask) == 0u) {
            clz++;
            mask >>= 1;
        }
    }
    r0 = clz >> 5;
    return r0;
}
