/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0822cab8 — S705 CM4 image, flash 0x0822CAB8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0822cab8__0822cab8.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   strh.w r3, [r1, #0x400]
 *   movs r3, #0x10
 *   str.w r3, [r1, #0x404]
 *   mov r0, r1
 *   b.w ext_0822b1d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b1d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0822cab8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0);
    *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0x400) = (uint16_t)r3;
    r3 = 0x10;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x404) = r3;
    uint32_t r0 = a1;
    return ext_0822b1d4(r0, a1, a2, r3);
}
