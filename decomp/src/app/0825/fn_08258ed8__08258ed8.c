/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08258ed8 — S705 CM4 image, flash 0x08258ED8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08258ed8__08258ed8.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   cbz r0, .L8258ee8_08258ed8
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   movs r2, #7
 *   adds r0, #0x11
 *   b.w ext_08301508
 *   .L8258ee8_08258ed8:
 *   bx lr
 *   .word 0x1423ae24  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08258ed8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = a0;
    uint32_t r2, r3;
    if (r0 == 0) return r0;
    r3 = 0x1423ae24u;
    r0 = *(uint32_t *)(uintptr_t)0x1423ae24;
    r2 = 7;
    r0 = r0 + 0x11;
    return ext_08301508(r0, r1, r2, r3);
}
