/*
 * fn_082e8ab2 — S865 CM4 image, flash 0x082e8ab2, 22 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   push {r4, lr}
 * .L82e8ab6_082e8ab2:
 *   cmp r3, r2
 *   blt .L82e8abc_082e8ab2
 *   pop {r4, pc}
 * .L82e8abc_082e8ab2:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L82e8ab6_082e8ab2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e8ab2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L82e8ab6_082e8ab2:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L82e8abc_082e8ab2;
    }
    return a0;

L82e8abc_082e8ab2:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L82e8ab6_082e8ab2;
}
