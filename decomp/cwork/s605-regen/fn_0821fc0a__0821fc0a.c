/*
 * fn_0821fc0a — S605 CM4 image, flash 0x0821FC0A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r4, #0xbc]
 *   cmp r3, r6
 *   beq .L821fc18_0821fc0a
 *   str.w r6, [r4, #0xbc]
 *   b ext_0821fbf6
 *   mov r4, sb
 *   b ext_0821fb90
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821fb90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fbf6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821fc0a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t sb = 0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xbc);
    if (r3 != r6) {
        goto L821fc18_0821fc0a;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xbc) = r6;
    return ext_0821fbf6(a0, a1, a2, r3);
L821fc18_0821fc0a:
    r4 = sb;
    return ext_0821fb90(a0, a1, a2, r3);
}
