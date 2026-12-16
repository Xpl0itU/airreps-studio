/*
 * fn_0823fe64 — S705 CM4 image, flash 0x0823fe64, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r0, #0x44
 *   bl ext_08302698
 *   mov r4, r0
 *   cbz r0, .L823fe7e_0823fe64
 *   movs r2, #0x44
 *   movs r1, #0
 *   bl ext_08301cd8
 *   mov r0, r4
 *   bl ext_0823fe28
 * .L823fe7e_0823fe64:
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823fe28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302698(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823fe64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r0 = 0x44;
    r0 = ext_08302698(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) {
        r2 = 0x44;
        r1 = 0;
        r0 = ext_08301cd8(r0, r1, r2, r3);
        r0 = r4;
        r0 = ext_0823fe28(r0, r1, r2, r3);
    }
    return r4;
}
