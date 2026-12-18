/*
 * fn_081d758c — S605 CM4 image, flash 0x081D758C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * cmp r0, #8
 * ittte ls
 * ldrls r3, [pc, #8]
 * strbls r0, [r3, #8]
 * movls r0, #0
 * mvnhi.w r0, #1
 * bx lr
 * .word 0x14209dc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d758c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 <= 8u) {
        r3 = *(uint32_t *)(uintptr_t)0x081d759c;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)a0;
        a0 = 0;
    } else {
        a0 = ~1u;
    }
    return a0;
}
