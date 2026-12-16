/*
 * fn_081e931e — S705 CM4 image, flash 0x081e931e, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [sp, #0x10]
 *   mov r4, r3
 *   bl ext_081e6370
 *   mov r2, r5
 *   mov r1, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_081e5ffc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5ffc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6370(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e931e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint32_t r4 = a3;
    uint32_t r0 = ext_081e6370(a0, a1, a2, a3);
    return ext_081e5ffc(r0, r4, r5, a3);
}
