/*
 * fn_08302b78 — S865 CM4 image, flash 0x08302b78, 26 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strd.w r3, r3, [r0, #8]
 *   strd.w r1, r2, [r0]
 *   mov r0, r3
 * .L8302b84_08302b78:
 *   cmp r3, r2
 *   blt .L8302b8a_08302b78
 *   bx lr
 * .L8302b8a_08302b78:
 *   str.w r0, [r1, r3, lsl #2]
 *   adds r3, #1
 *   b .L8302b84_08302b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08302b78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r1 = a1;
    uint32_t r0;

    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a2;
    r0 = r3;

L8302b84_08302b78:
    if ((int32_t)r3 < (int32_t)a2) {
        goto L8302b8a_08302b78;
    }
    return r0;

L8302b8a_08302b78:
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + (r3 << 2)) = r0;
    r3 = r3 + 1;
    goto L8302b84_08302b78;
}
