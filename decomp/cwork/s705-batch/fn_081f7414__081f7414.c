/*
 * fn_081f7414 — S705 CM4 image, flash 0x081f7414, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   ldr r0, [pc, #8]
 *   it ne
 *   movne r0, #0
 *   bx lr
 *   .word 0x08307560  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f7414(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08307560;
    if (a0 != 1) {
        r0 = 0;
    }
    return r0;
}
