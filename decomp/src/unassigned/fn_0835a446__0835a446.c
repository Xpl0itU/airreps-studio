/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0835a446 — S705 CM4 image, flash 0x0835A446, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835a446__0835a446.c.
 *
 * Original disassembly:
 *   ldrh r2, [r0]
 *   movs r1, #0x21
 *   strb r1, [r0, r2]
 *   movs r1, #7
 *   b.w ext_08356fc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835a446(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = *(uint16_t *)(uintptr_t)r0;
    r1 = 0x21;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r1;
    r1 = 7;
    return ext_08356fc8(r0, r1, r2, r3);
}
