/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082e47ca — S605 CM4 image, flash 0x082E47CA, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e47ca__082e47ca.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082cf10c
 *   cbz r0, .L82e47dc_082e47ca
 *   ldrb.w r0, [r0, #0x261]
 *   ubfx.w r0, r0, #3, #2
 *   .L82e47da_082e47ca:
 *   pop {r3, pc}
 *   .L82e47dc_082e47ca:
 *   movs r0, #0xff
 *   b .L82e47da_082e47ca
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf10c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e47ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082cf10c(a0, a1, a2, a3);
    if (r0 == 0) goto L82e47dc_082e47ca;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x261);
    r0 = (r0 >> 3) & 0x3u;
L82e47da_082e47ca:
    return r0;
L82e47dc_082e47ca:
    return 0xff;
}
