/*
 * fn_082e097e — S705 CM4 image, flash 0x082e097e, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #0x44]
 *   cbz r3, .L82e0990_082e097e
 *   mov r2, r3
 *   .L82e0984_082e097e:
 *   cmp r2, r0
 *   beq .L82e0994_082e097e
 *   ldr.w r2, [r2, #0x238]
 *   cmp r3, r2
 *   bne .L82e0984_082e097e
 *   .L82e0990_082e097e:
 *   movs r0, #0
 *   bx lr
 *   .L82e0994_082e097e:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e097e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2, r3;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x44);
    if (r3 == 0) {
        goto L82e0990_082e097e;
    }
    r2 = r3;
L82e0984_082e097e:
    if (r2 == r0) {
        goto L82e0994_082e097e;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x238);
    if (r3 != r2) {
        goto L82e0984_082e097e;
    }
L82e0990_082e097e:
    return 0;
L82e0994_082e097e:
    return 1;
}
