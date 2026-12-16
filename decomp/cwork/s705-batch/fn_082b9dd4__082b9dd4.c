/*
 * fn_082b9dd4 — S705 CM4 image, flash 0x082b9dd4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #2
 *   movs r1, #0x31
 *   mov r0, r5
 *   bl ext_082cf38c
 *   movs r3, #0x17
 *   b ext_082b9d0e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9d0e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf38c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9dd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r5;
    uint32_t sp0;

    r3 = 1;
    sp0 = r3;
    r2 = 0;
    r3 = 2;
    r1 = 0x31;
    r0 = r5;
    r0 = ext_082cf38c(r0, r1, r2, r3);
    r3 = 0x17;
    return ext_082b9d0e(r0, r1, r2, r3);
}
