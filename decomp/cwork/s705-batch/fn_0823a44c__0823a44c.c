/*
 * fn_0823a44c — S705 CM4 image, flash 0x0823a44c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxth r0, r0
 *   cmp r0, #0xf
 *   itte ls
 *   ldrls r3, [pc, #4]
 *   ldrbls r0, [r3, r0]
 *   movhi r0, #0
 *   bx lr
 *   .word 0x0830d96a  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823a44c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 1u;
    r0 = r0 & 0xffffu;
    if (r0 <= 0xfu) {
        uint32_t r3 = 0x0830d96au;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
    } else {
        r0 = 0u;
    }
    return r0;
}
