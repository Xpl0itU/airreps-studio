/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08351f28 — S605 CM4 image, flash 0x08351F28, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08351f28__08351f28.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0, #8]
 *   cbz r0, .L8351f38_08351f28
 *   bl ext_08342ed0
 *   movs r3, #0
 *   str r3, [r4, #8]
 *   .L8351f38_08351f28:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ed0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08351f28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);

    if (r0 != 0) {
        r0 = ext_08342ed0(r0, a1, a2, a3);
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = 0;
    }
    return r0;
}
