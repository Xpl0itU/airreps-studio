/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08240a18 — S605 CM4 image, flash 0x08240A18, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08240a18__08240a18.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r6, [pc, #0x1c]
 *   ldrb r0, [r6]
 *   cbz r0, .L8240a34_08240a18
 *   ldr r4, [pc, #0x18]
 *   ldr r5, [pc, #0x1c]
 *   ldrh r2, [r4]
 *   ldr r1, [r5]
 *   bl ext_0823f7d4
 *   movs r3, #0
 *   strb r3, [r6]
 *   str r3, [r5]
 *   strh r3, [r4]
 *   .L8240a34_08240a18:
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423a354  @ pool +0x20
 *   .word 0x1423a35c  @ pool +0x24
 *   .word 0x1423a358  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823f7d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240a18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0x1423a354;
    uint32_t r0 = *(uint8_t *)(uintptr_t)r6;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 != 0) {
        uint32_t r4 = 0x1423a35c;
        uint32_t r5 = 0x1423a358;
        r2 = *(uint16_t *)(uintptr_t)r4;
        r1 = *(uint32_t *)(uintptr_t)r5;
        r0 = ext_0823f7d4(r0, r1, r2, r3);
        r3 = 0;
        *(uint8_t *)(uintptr_t)r6 = 0;
        *(uint32_t *)(uintptr_t)r5 = 0;
        *(uint16_t *)(uintptr_t)r4 = 0;
    }
    return r0;
}
