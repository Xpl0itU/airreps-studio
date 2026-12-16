/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825b41c — S705 CM4 image, flash 0x0825B41C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825b41c__0825b41c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L825b426_0825b41c
 *   ldrb r0, [r3, #0xa]
 *   bx lr
 *   .L825b426_0825b41c:
 *   movs r0, #0x22
 *   bx lr
 *   .word 0x1423aec8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825b41c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec8;
    if (r3 == 0) {
        return 0x22;
    }
    return *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa);
}
