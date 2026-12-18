/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082581f0 — S705 CM4 image, flash 0x082581F0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082581f0__082581f0.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r3, lr}
 *   mov r0, r1
 *   bl ext_0822a2c4
 *   cbz r0, .L8258200_082581f0
 *   subs r0, #1
 *   uxtb r0, r0
 *   .L8258200_082581f0:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822a2c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082581f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r1 = 0;
    r0 = r1;
    r0 = ext_0822a2c4(r0, r1, r2, r3);
    if (r0 != 0) {
        r0 = r0 - 1;
        r0 = r0 & 0xff;
    }
    return r0;
}
