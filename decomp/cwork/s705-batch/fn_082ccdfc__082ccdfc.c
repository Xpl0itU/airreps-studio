/*
 * fn_082ccdfc — S705 CM4 image, flash 0x082ccdfc, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   adds r3, #0xc
 *   mov r2, r3
 *   .L82cce04_082ccdfc:
 *   cbnz r0, .L82cce0a_082ccdfc
 *   movs r0, #1
 *   bx lr
 *   .L82cce0a_082ccdfc:
 *   ldr r2, [r2, #4]
 *   subs r0, #1
 *   cmp r3, r2
 *   uxtb r0, r0
 *   bne .L82cce04_082ccdfc
 *   movs r0, #0
 *   bx lr
 *   .word 0x14244654  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ccdfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r2, r3;
    r3 = 0x14244654;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r3 = r3 + 0xc;
    r2 = r3;
    r0 = a0;
L82cce04_082ccdfc:
    if (r0 == 0) {
        return 1;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    r0 = r0 - 1;
    r0 = r0 & 0xff;
    if (r3 != r2) {
        goto L82cce04_082ccdfc;
    }
    return 0;
}
