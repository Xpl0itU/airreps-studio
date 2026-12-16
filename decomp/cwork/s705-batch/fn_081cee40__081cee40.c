/*
 * fn_081cee40 — S705 CM4 image, flash 0x081cee40, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0xa
 *   mla.w r0, r2, r0, r3
 *   adds r0, #0x10
 *   bx lr
 *   .word 0x08304844  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cee40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x08304844u;
    uint32_t r2 = 0xau;
    uint32_t r0 = r2 * a0 + r3;
    r0 = r0 + 0x10;
    return r0;
}
