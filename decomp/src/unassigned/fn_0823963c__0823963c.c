/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823963c — S605 CM4 image, flash 0x0823963C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823963c__0823963c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #1
 *   ldrb r0, [r3, #0xc]
 *   strb r2, [r3, #0xd]
 *   add.w r1, r3, #0x10
 *   b.w ext_08239300
 *   .word 0x14235a78  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08239300(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823963c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14235a78;
    uint32_t r2 = 1;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xc);
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xd) = (uint8_t)r2;
    uint32_t r1 = r3 + 0x10;
    return ext_08239300(r0, r1, r2, r3);
}
