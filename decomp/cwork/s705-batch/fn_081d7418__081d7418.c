/*
 * fn_081d7418 — S705 CM4 image, flash 0x081d7418, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0xc
 *   ittte ls
 *   ldrls r3, [pc, #0xc]
 *   strbls.w r0, [r3, #0x38]
 *   movls r0, #0
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x1420a310  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d7418(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 0xc) {
        uint32_t r3 = 0x1420a310;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x38) = (uint8_t)a0;
        return 0;
    }
    return 0xfffffffeu;
}
