/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823f0ec — S705 CM4 image, flash 0x0823F0EC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823f0ec__0823f0ec.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r6, [pc, #0x1c]
 *   ldrb r0, [r6]
 *   cbz r0, .L823f108_0823f0ec
 *   ldr r4, [pc, #0x18]
 *   ldr r5, [pc, #0x1c]
 *   ldrh r2, [r4]
 *   ldr r1, [r5]
 *   bl ext_0823dea8
 *   movs r3, #0
 *   strb r3, [r6]
 *   str r3, [r5]
 *   strh r3, [r4]
 *   .L823f108_0823f0ec:
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423a388  @ pool +0x20
 *   .word 0x1423a390  @ pool +0x24
 *   .word 0x1423a38c  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823dea8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823f0ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0x1423a388u;
    uint32_t r0 = *(uint8_t *)(uintptr_t)r6;
    if (r0 != 0) {
        uint32_t r4 = 0x1423a390u;
        uint32_t r5 = 0x1423a38cu;
        uint32_t r2 = *(uint16_t *)(uintptr_t)r4;
        uint32_t r1 = *(uint32_t *)(uintptr_t)r5;
        r0 = ext_0823dea8(r0, r1, r2, a3);
        uint32_t r3 = 0;
        *(uint8_t *)(uintptr_t)r6 = (uint8_t)r3;
        *(uint32_t *)(uintptr_t)r5 = r3;
        *(uint16_t *)(uintptr_t)r4 = (uint16_t)r3;
    }
    return r0;
}
