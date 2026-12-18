/*
 * fn_083149f4 — S605 CM4 image, flash 0x083149F4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   adr r3, #4
 *   subs r3, #1
 *   b ext_083143fc
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_083143fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083149f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 4;
    r3 = r3 - 1;
    return ext_083143fc(a0, a1, a2, r3);
}
