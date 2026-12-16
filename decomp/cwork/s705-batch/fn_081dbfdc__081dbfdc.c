/*
 * fn_081dbfdc — S705 CM4 image, flash 0x081dbfdc, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldr r0, [r3, #0x54]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x14206d88  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbfdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    r3 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x54);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
