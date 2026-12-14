/*
 * fn_0834328e — S865 CM4 image, flash 0x0834328e, 16 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [r0, #0x18]
 *   movs r3, #0
 * .L8343292_0834328e:
 *   cmp r3, r1
 *   bls .L8343298_0834328e
 *   bx lr
 * .L8343298_0834328e:
 *   ldr r3, [r0, #0x18]
 *   subs r3, r3, r2
 *   b .L8343292_0834328e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834328e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    uint32_t r3 = 0;

L8343292_0834328e:
    if (r3 <= a1) {
        goto L8343298_0834328e;
    }
    return a0;

L8343298_0834328e:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x18);
    r3 = r3 - r2;
    goto L8343292_0834328e;
}
