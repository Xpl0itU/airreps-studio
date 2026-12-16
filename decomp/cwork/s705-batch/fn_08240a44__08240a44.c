/*
 * fn_08240a44 — S705 CM4 image, flash 0x08240a44, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   strb r0, [r3, #4]
 *   cbz r0, .L8240a4e_08240a44
 *   b.w ext_08240a04
 * .L8240a4e_08240a44:
 *   b.w ext_082409c4
 *   .word 0x1423a7a4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082409c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240a04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240a44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)0x1423a7a4u + 4) = (uint8_t)a0;
    if (a0 != 0)
        return ext_08240a04(a0, a1, a2, a3);
    return ext_082409c4(a0, a1, a2, a3);
}
