/*
 * fn_081d492e — S705 CM4 image, flash 0x081d492e, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r2, r0
 *   cbz r0, .L81d493e_081d492e
 *   movs r3, #0
 *   mov r2, r3
 *   .L81d4936_081d492e:
 *   movs r1, #1
 *   movs r0, #0x12
 *   b.w ext_081d1588
 *   .L81d493e_081d492e:
 *   movs r3, #1
 *   b .L81d4936_081d492e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d492e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r3;
    if (a0 == 0) {
        r3 = 1;
    } else {
        r3 = 0;
        r2 = 0;
    }
    return ext_081d1588(0x12, 1, r2, r3);
}
