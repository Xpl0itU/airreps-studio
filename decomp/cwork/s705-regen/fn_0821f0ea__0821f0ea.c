/*
 * fn_0821f0ea — S705 CM4 image, flash 0x0821F0EA, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r4, #0xbc]
 *   cmp r3, r6
 *   beq .L821f0f8_0821f0ea
 *   str.w r6, [r4, #0xbc]
 *   b ext_0821f0d6
 * .L821f0f8_0821f0ea:
 *   mov r4, sb
 *   b ext_0821f070
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f0d6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f0ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t sb = 0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xbc);
    if (r3 == r6) {
        r4 = sb;
        return ext_0821f070(a0, a1, a2, r3);
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xbc) = r6;
    return ext_0821f0d6(a0, a1, a2, r3);
}
