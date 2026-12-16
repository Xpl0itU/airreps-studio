/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081efedc — S705 CM4 image, flash 0x081EFEDC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081efedc__081efedc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L81efee8_081efedc
 *   strb r0, [r3, #6]
 *   movs r0, #0
 *   bx lr
 *   .L81efee8_081efedc:
 *   movs r0, #1
 *   bx lr
 *   .word 0x142311d8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081efedc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142311d8;
    if (r3 == 0) {
        return 1;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint8_t)a0;
    return 0;
}
