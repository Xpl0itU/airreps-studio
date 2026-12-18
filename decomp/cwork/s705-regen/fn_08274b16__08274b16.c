/*
 * fn_08274b16 — S705 CM4 image, flash 0x08274B16, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [sp, #0xc]
 *   movs r2, #6
 *   adds r1, #0x23
 *   mov r0, r4
 *   bl ext_0827fa10
 *   movs r3, #0x38
 *   strb r3, [r4, #6]
 *   b ext_08274a5a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08274a5a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827fa10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08274b16(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t sp = 0;

    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0xc);
    r2 = 6;
    r1 += 0x23;
    r0 = r4;
    r0 = ext_0827fa10(r0, r1, r2, r3);
    r3 = 0x38;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 6) = (uint8_t)r3;
    return ext_08274a5a(r0, r1, r2, r3);
}
