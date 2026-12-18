/*
 * fn_081ccce0 — S605 CM4 image, flash 0x081CCCE0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   itttt ls
 *   ldrls r3, [pc, #0x10]
 *   ldrls r3, [r3, r0, lsl #2]
 *   movls r2, #1
 *   movls r0, #0
 *   ite ls
 *   strbls r2, [r3, #7]
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x083082e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2;
    uint32_t r3;
    if (a0 <= 0x15u) {
        r3 = *(uint32_t *)(uintptr_t)((uint8_t *)(uintptr_t)0x083082e8u + (a0 << 2));
        r2 = 1u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = r2;
        a0 = 0;
    } else {
        a0 = 0xfffffffeu;
    }
    return a0;
}
