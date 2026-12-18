/*
 * fn_081cccfc — S605 CM4 image, flash 0x081CCCFC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   itttt ls
 *   ldrls r3, [pc, #0x10]
 *   ldrls.w r3, [r3, r0, lsl #2]
 *   movls r0, #0
 *   strbls r0, [r3, #7]
 *   it hi
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x083082e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cccfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 <= 0x15u) {
        r3 = *(uint32_t *)(uintptr_t)0x081ccd14u;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
        a0 = 0u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)a0;
        return a0;
    }
    return 0xfffffffeu;
}
