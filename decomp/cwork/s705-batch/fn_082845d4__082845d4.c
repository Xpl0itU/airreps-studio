/*
 * fn_082845d4 — S705 CM4 image, flash 0x082845d4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L82845e8_082845d4
 *   ldr r0, [r0, #0x24]
 *   cbz r0, .L82845e8_082845d4
 *   bl ext_08301c48
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x24]
 * .L82845e8_082845d4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082845d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 == 0)
        goto L82845e8_082845d4;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x24);
    if (r0 == 0)
        goto L82845e8_082845d4;
    r0 = ext_08301c48(r0, a1, a2, a3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x24) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28) = r3;
L82845e8_082845d4:
    return r0;
}
