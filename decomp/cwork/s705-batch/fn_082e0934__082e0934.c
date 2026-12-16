/*
 * fn_082e0934 — S705 CM4 image, flash 0x082e0934, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   movs r2, #5
 *   .L82e0938_082e0934:
 *   subs r2, #1
 *   ands.w r2, r2, #0xff
 *   bne .L82e0942_082e0934
 *   bx lr
 *   .L82e0942_082e0934:
 *   strd.w r3, r3, [r3, #0x238]
 *   add.w r3, r3, #0x24c
 *   b .L82e0938_082e0934
 *   .word 0x040277b4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e0934(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;

    r3 = 0x040277b4u;
    r2 = 5;
L82e0938_082e0934:
    r2 = r2 - 1;
    r2 = r2 & 0xffu;
    if (r2 != 0) {
        goto L82e0942_082e0934;
    }
    return a0;
L82e0942_082e0934:
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x238) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x23c) = r3;
    r3 = r3 + 0x24cu;
    goto L82e0938_082e0934;
}
