/*
 * fn_0834c12c — S605 CM4 image, flash 0x0834C12C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r1, [r1]
 *   movw.w r3, #0x101
 *   add r1, r4
 *   strh.w r3, [r0, #0x64]
 *   ldr r3, [r1, #8]
 *   str r3, [r0, #0x68]
 *   movs r2, #0xa
 *   adds r1, #0xc
 *   adds r0, #0x6c
 *   bl ext_0833e924
 *   b ext_0834c06e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833e924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c06e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834c12c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;

    a1 = *(uint16_t *)((uint8_t *)(uintptr_t)a1);
    a3 = 0x101;
    a1 = a1 + r4;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x64) = (uint16_t)a3;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x68) = a3;
    a2 = 0xa;
    a1 = a1 + 0xc;
    a0 = a0 + 0x6c;
    a0 = ext_0833e924(a0, a1, a2, a3);
    return ext_0834c06e(a0, a1, a2, a3);
}
