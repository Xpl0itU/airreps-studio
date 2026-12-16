/*
 * fn_0827dc20 — S705 CM4 image, flash 0x0827dc20, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3, #0x30]
 * .L827dc24_0827dc20:
 *   mov r3, r2
 *   ldr r2, [r2]
 *   cbz r3, .L827dc30_0827dc20
 *   ldrh r1, [r3, #4]
 *   cmp r1, r0
 *   bne .L827dc24_0827dc20
 * .L827dc30_0827dc20:
 *   add.w r0, r3, #0x22
 *   bx lr
 *   .word 0x14241034  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827dc20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)(uintptr_t)(0x14241034 + 0x30);
    uint32_t r3 = 0;
    uint32_t r1 = 0;
    for (;;) {
        r3 = r2;
        r2 = *(uint32_t *)(uintptr_t)r2;
        if (r3 == 0) {
            break;
        }
        r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 4);
        if (r1 == a0) {
            break;
        }
    }
    return r3 + 0x22;
}
