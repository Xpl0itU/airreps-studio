/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-O2, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082c710c — S705 CM4 image, flash 0x082C710C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c710c__082c710c.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #5]
 *   cbnz r3, .L82c7114_082c710c
 *   b.w ext_082c7030
 *   .L82c7114_082c710c:
 *   b.w ext_082c70a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c7030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c70a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c710c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
    if (r3 != 0) {
        goto L82c7114_082c710c;
    }
    return ext_082c7030(a0, a1, a2, r3);
L82c7114_082c710c:
    return ext_082c70a0(a0, a1, a2, r3);
}
