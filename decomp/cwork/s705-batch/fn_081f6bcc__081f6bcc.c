/*
 * fn_081f6bcc — S705 CM4 image, flash 0x081f6bcc, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r0, .L81f6bd4_081f6bcc
 *   .L81f6bd0_081f6bcc:
 *   movs r0, #0
 *   .L81f6bd2_081f6bcc:
 *   pop {r3, pc}
 *   .L81f6bd4_081f6bcc:
 *   bl ext_081f6d24
 *   cmp r0, #0
 *   beq .L81f6bd0_081f6bcc
 *   adds r0, #8
 *   b .L81f6bd2_081f6bcc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f6d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = ext_081f6d24(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    return r0 + 8;
}
