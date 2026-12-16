/*
 * fn_08294358 — S705 CM4 image, flash 0x08294358, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082e272c
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e272c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082e272c(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
