/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082fceee — S605 CM4 image, flash 0x082FCEEE, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082fceee__082fceee.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movw.w r3, #0x7fff
 *   cmp r0, r3
 *   beq .L82fcf02_082fceee
 *   movs r2, #3
 *   bl ext_082fb510
 *   sxtb r0, r0
 *   .L82fcf00_082fceee:
 *   pop {r3, pc}
 *   .L82fcf02_082fceee:
 *   movs r0, #0
 *   b .L82fcf00_082fceee
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fb510(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082fceee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 == 0x7fffu) {
        r0 = 0;
    } else {
        r0 = ext_082fb510(a0, a1, 3, 0x7fffu);
        r0 = (uint32_t)(int32_t)(int8_t)r0;
    }
    return r0;
}
