/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08259e68 — S605 CM4 image, flash 0x08259E68, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08259e68__08259e68.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L8259e74_08259e68
 *   ldrb.w r0, [r3, #0x2c]
 *   bx lr
 *   .L8259e74_08259e68:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1423adb4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08259e68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x1423adb4u;
    r3 = *(uint32_t *)(uintptr_t)r3;
    if (r3 == 0) {
        return 1;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x2c);
    return r0;
}
