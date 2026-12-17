/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08283bbc — S605 CM4 image, flash 0x08283BBC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08283bbc__08283bbc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08273694
 *   cbz r0, .L8283bd2_08283bbc
 *   ldr r3, [r0, #0x30]
 *   cbnz r3, .L8283bd4_08283bbc
 *   ldr r3, [r0, #0x34]
 *   ldr r0, [pc, #0xc]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   .L8283bd2_08283bbc:
 *   pop {r3, pc}
 *   .L8283bd4_08283bbc:
 *   ldr r0, [pc, #0]
 *   b .L8283bd2_08283bbc
 *   .word 0x03fffffa  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08273694(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283bbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_08273694(r0, r1, r2, r3);
    if (r0 == 0)
        goto L8283bd2_08283bbc;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x30);
    if (r3 != 0)
        goto L8283bd4_08283bbc;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x34);
    r0 = 0x03fffffa;
    if (r3 == 0)
        r0 = 0;
    goto L8283bd2_08283bbc;
L8283bd4_08283bbc:
    r0 = 0x03fffffa;
    goto L8283bd2_08283bbc;
L8283bd2_08283bbc:
    return r0;
}
