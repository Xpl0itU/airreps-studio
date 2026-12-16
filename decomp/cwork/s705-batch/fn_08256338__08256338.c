/*
 * fn_08256338 — S705 CM4 image, flash 0x08256338, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0]
 *   bx lr
 *   .word 0x1423ad8b  @ pool +0x4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08256338(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    r0 = 0x1423ad8b;
    return r0;
}
