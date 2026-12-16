/*
 * fn_08287ae8 — S705 CM4 image, flash 0x08287ae8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   add r1, sp, #0x20
 *   mov r0, r4
 *   bl ext_08287700
 *   b ext_08287998
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08287700(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08287ae8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint8_t stack[0x40];
    uint32_t r1 = (uint32_t)(uintptr_t)(stack + 0x20);
    uint32_t r0 = ext_08287700(r4, r1, a2, a3);
    return ext_08287998(r0, r1, a2, a3);
}
