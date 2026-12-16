/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08253748 — S705 CM4 image, flash 0x08253748, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08253748__08253748.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08253d24
 *   cbz r0, .L8253758_08253748
 *   ldrh r3, [r0, #4]
 *   cbz r3, .L8253758_08253748
 *   ldr r0, [r0]
 *   .L8253756_08253748:
 *   pop {r3, pc}
 *   .L8253758_08253748:
 *   mov.w r0, #-1
 *   b .L8253756_08253748
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253748(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08253d24(a0, a1, a2, a3);
    if (r0 == 0)
        return 0xffffffffu;
    uint16_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r3 == 0)
        return 0xffffffffu;
    return *(uint32_t *)(uintptr_t)r0;
}
