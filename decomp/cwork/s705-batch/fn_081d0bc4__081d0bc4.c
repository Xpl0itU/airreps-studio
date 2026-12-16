/*
 * fn_081d0bc4 — S705 CM4 image, flash 0x081d0bc4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   push {r3, lr}
 *   bne .L81d0bd2_081d0bc4
 *   bl ext_08302658
 * .L81d0bce_081d0bc4:
 *   movs r0, #0
 *   pop {r3, pc}
 * .L81d0bd2_081d0bc4:
 *   bl ext_081d0a84
 *   b .L81d0bce_081d0bc4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0a84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302658(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0bc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 2) {
        (void)ext_08302658(a0, a1, a2, a3);
    } else {
        (void)ext_081d0a84(a0, a1, a2, a3);
    }
    return 0;
}
