/*
 * fn_082581f0 — S705 CM4 image, flash 0x082581f0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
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
