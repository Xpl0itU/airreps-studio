/*
 * fn_0828e73a — S865 CM4 image, flash 0x0828e73a, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 * .L828e73c_0828e73a:
 *   adds r3, #1
 *   cmp r3, r1
 *   bhs .L828e744_0828e73a
 *   cbnz r0, .L828e746_0828e73a
 * .L828e744_0828e73a:
 *   bx lr
 * .L828e746_0828e73a:
 *   ldr r0, [r0]
 *   b .L828e73c_0828e73a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828e73a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;

L828e73c_0828e73a:
    r3 = r3 + 1;
    if (r3 >= a1) {
        goto L828e744_0828e73a;
    }
    if (r0 != 0) {
        goto L828e746_0828e73a;
    }

L828e744_0828e73a:
    return r0;

L828e746_0828e73a:
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
    goto L828e73c_0828e73a;
}
