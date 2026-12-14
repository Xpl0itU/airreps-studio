/*
 * fn_081e998a — S865 CM4 image, flash 0x081e998a, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   movs r0, #0
 * .L81e998e_081e998a:
 *   cbnz r3, .L81e9992_081e998a
 *   bx lr
 * .L81e9992_081e998a:
 *   ldr r3, [r3, #8]
 *   adds r0, #1
 *   b .L81e998e_081e998a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e998a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r0 = 0;

L81e998e_081e998a:
    if (r3 != 0) {
        goto L81e9992_081e998a;
    }
    return r0;

L81e9992_081e998a:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r0 = r0 + 1;
    goto L81e998e_081e998a;
}
