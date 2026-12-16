/*
 * fn_0833c640 — S705 CM4 image, flash 0x0833c640, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L833c64e_0833c640
 *   bl ext_0833c5f4
 * .L833c64a_0833c640:
 *   movs r0, #0
 *   pop {r3, pc}
 * .L833c64e_0833c640:
 *   bl ext_0835e690
 *   b .L833c64a_0833c640
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833c5f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e690(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833c640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 2)
        goto L833c64e_0833c640;
    (void)ext_0833c5f4(a0, a1, a2, a3);
L833c64a_0833c640:
    return 0;
L833c64e_0833c640:
    (void)ext_0835e690(a0, a1, a2, a3);
    goto L833c64a_0833c640;
}
