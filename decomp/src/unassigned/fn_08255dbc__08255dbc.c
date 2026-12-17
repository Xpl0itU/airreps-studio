/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255dbc — S605 CM4 image, flash 0x08255DBC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255dbc__08255dbc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldrb r3, [r4, #2]
 *   cbz r3, .L8255dd8_08255dbc
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08305298
 *   ldrb r0, [r4, #1]
 *   bl ext_081e10e8
 *   movs r3, #0
 *   strb r3, [r4, #2]
 *   .L8255dd8_08255dbc:
 *   pop {r4, pc}
 *   .word 0x1423acd4  @ pool +0x20
 *   .word 0x060b52bf  @ pool +0x24
 *   .word 0x08334ec0  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e10e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255dbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    r4 = 0x1423acd4;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    if (r3 != 0) {
        r1 = 0x060b52bf;
        r0 = 0x08334ec0;
        r2 = 0;
        r0 = ext_08305298(r0, r1, r2, r3);
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1);
        r0 = ext_081e10e8(r0, r1, r2, r3);
        r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r3;
    }
L8255dd8_08255dbc:
    return r0;
}
