/*
 * fn_082ab810 — S705 CM4 image, flash 0x082ab810, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082cee40
 *   cbz r0, .L82ab81e_082ab810
 *   bl ext_08301ba8
 *   movs r0, #1
 * .L82ab81e_082ab810:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cee40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ab810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082cee40(a0, a1, a2, a3);
    if (r0 != 0) {
        (void)ext_08301ba8(r0, a1, a2, a3);
        r0 = 1;
    }
    return r0;
}
