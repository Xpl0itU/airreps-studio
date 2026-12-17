/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082ae4a4 — S605 CM4 image, flash 0x082AE4A4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ae4a4__082ae4a4.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   mov r5, r1
 *   mov r4, r0
 *   adds r5, #2
 *   mov r6, r2
 *   ldr r0, [r2]
 *   add.w r4, r4, r5, lsl #3
 *   bl ext_08305558
 *   movs r3, #0
 *   str r3, [r6]
 *   str r3, [r4, #8]
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ae4a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a0;
    uint32_t r6;
    uint32_t r0;
    r5 = r5 + 2;
    r6 = a2;
    r0 = *(uint32_t *)(uintptr_t)a2;
    r4 = r4 + (r5 << 3);
    r0 = ext_08305558(r0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r6 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = 0;
    return r0;
}
