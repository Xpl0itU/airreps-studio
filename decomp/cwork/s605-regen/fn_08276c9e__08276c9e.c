/*
 * fn_08276c9e — S605 CM4 image, flash 0x08276C9E, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [sp, #0xc]
 *   movs r2, #6
 *   adds r1, #0x23
 *   mov r0, r4
 *   bl ext_08281b70
 *   b ext_08276bba
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08276bba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276c9e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t sp_mem[4] = {0};
    uintptr_t sp = (uintptr_t)sp_mem;
    uint32_t r1 = *(uint32_t *)((uint8_t *)sp + 0xc);
    uint32_t r2 = 6;
    r1 += 0x23;
    uint32_t r0 = r4;
    r0 = ext_08281b70(r0, r1, r2, a3);
    return ext_08276bba(r0, r1, r2, a3);
}
