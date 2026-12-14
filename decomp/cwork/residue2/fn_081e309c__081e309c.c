/*
 * fn_081e309c — S865 CM4 image, flash 0x081e309c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r1, .L81e30a6_081e309c
 *   ldr r3, [r0]
 *   ldr r0, [r0, #0xc]
 * .L81e30a2_081e309c:
 *   subs r0, r3, r0
 *   bx lr
 * .L81e30a6_081e309c:
 *   ldr r3, [r0, #0x1c]
 *   ldr r0, [r0, #0x28]
 *   b .L81e30a2_081e309c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e309c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (a1 == 0) {
        goto L81e30a6_081e309c;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    goto L81e30a2_081e309c;

L81e30a6_081e309c:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);

L81e30a2_081e309c:
    return r3 - r0;
}
