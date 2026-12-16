/*
 * fn_081ccce0 — S705 CM4 image, flash 0x081ccce0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   itttt ls
 *   ldrls r3, [pc, #0x10]
 *   ldrls.w r3, [r3, r0, lsl #2]
 *   movls r2, #1
 *   movls r0, #0
 *   ite ls
 *   strbls r2, [r3, #7]
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x083044ec  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 <= 0x15u) {
        uint32_t r3 = 0x083044ecu;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
        uint32_t r2 = 1u;
        uint32_t r0 = 0u;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)r2;
        return r0;
    }
    return 0xfffffffeu;
}
