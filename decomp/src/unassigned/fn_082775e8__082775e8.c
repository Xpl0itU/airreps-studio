/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082775e8 — S605 CM4 image, flash 0x082775E8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082775e8__082775e8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldrb r4, [r3, #1]
 *   cbz r4, .L8277602_082775e8
 *   movs r3, #0x2d
 *   movs r2, #1
 *   smlabb.w r4, r3, r4, r2
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   mov r3, r4
 *   bl ext_081fcde4
 *   .L8277602_082775e8:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14208460  @ pool +0x20
 *   .word 0x06046c38  @ pool +0x24
 *   .word 0x0830b793  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcde4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082775e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14208460u;
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    if (r4 != 0) {
        r3 = 0x2d;
        uint32_t r2 = 1;
        r4 = (uint32_t)((int32_t)r2 + (int32_t)(int16_t)r3 * (int32_t)(int16_t)r4);
        uint32_t r1 = 0x06046c38u;
        uint32_t r0 = 0x0830b793u;
        r3 = r4;
        (void)ext_081fcde4(r0, r1, r2, r3);
    }
    return r4;
}
