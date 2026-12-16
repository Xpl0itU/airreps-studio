/*
 * fn_08293194 — S705 CM4 image, flash 0x08293194, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082e2794
 *   cmp r0, #0
 *   ldr r0, [pc, #4]
 *   it ne
 *   movne r0, #0
 *   pop {r3, pc}
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e2794(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08293194(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r = ext_082e2794(a0, a1, a2, a3);
    uint32_t r0 = 0x03fffff1;
    if (r != 0) {
        r0 = 0;
    }
    return r0;
}
