/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cbf6c — S705 CM4 image, flash 0x082CBF6C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cbf6c__082cbf6c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3]
 *   cbz r2, .L82cbf76_082cbf6c
 *   subs r2, #1
 *   strb r2, [r3]
 *   .L82cbf76_082cbf6c:
 *   ldrb r3, [r3]
 *   ldr r1, [pc, #0xc]
 *   movs r2, #1
 *   movs r0, #0
 *   b.w ext_081fd324
 *   .word 0x14242a86  @ pool +0x18
 *   .word 0x06059d37  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cbf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r3 = 0x14242a86;
    r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r2 = r2 - 1;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    }
    r3 = *(uint8_t *)(uintptr_t)r3;
    r1 = 0x06059d37;
    r2 = 1;
    r0 = 0;
    return ext_081fd324(r0, r1, r2, r3);
}
