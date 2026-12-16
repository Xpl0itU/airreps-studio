/*
 * fn_0835729c — S705 CM4 image, flash 0x0835729c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldrb.w r2, [r3, #0xe0c]
 *   cbnz r2, .L83572b4_0835729c
 *   ldrb.w r0, [r3, #0xe54]
 *   cbz r0, .L83572b2_0835729c
 *   addw.w r3, r3, #0xe4c
 * .L83572ae_0835729c:
 *   add.w r0, r3, #8
 * .L83572b2_0835729c:
 *   bx lr
 * .L83572b4_0835729c:
 *   addw.w r3, r3, #0xe04
 *   b .L83572ae_0835729c
 *   .word 0x04025b98  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835729c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98u;
    uint32_t r0;
    if (*(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xe0c) != 0) {
        r3 = r3 + 0xe04;
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xe54);
        if (r0 == 0) {
            return r0;
        }
        r3 = r3 + 0xe4c;
    }
    return r3 + 8;
}
