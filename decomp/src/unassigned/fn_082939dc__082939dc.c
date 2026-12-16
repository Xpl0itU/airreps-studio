/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082939dc — S705 CM4 image, flash 0x082939DC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082939dc__082939dc.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r1]
 *   cbz r3, .L82939f6_082939dc
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cbz r2, .L82939f6_082939dc
 *   movs r2, #0
 *   strb r2, [r1]
 *   ldr r0, [pc, #0x10]
 *   strb r2, [r3]
 *   mov r1, r2
 *   b.w ext_081fd538
 *   .L82939f6_082939dc:
 *   bx lr
 *   .word 0x14241525  @ pool +0x1c
 *   .word 0x14241524  @ pool +0x20
 *   .word 0x24000016  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd538(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082939dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x14241525;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r1;
    if (r3 == 0) {
        return a0;
    }
    r3 = 0x14241524;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0) {
        return a0;
    }
    r2 = 0;
    *(uint8_t *)(uintptr_t)r1 = (uint8_t)r2;
    uint32_t r0 = 0x24000016;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r1 = r2;
    return ext_081fd538(r0, r1, r2, r3);
}
