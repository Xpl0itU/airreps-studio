/*
 * fn_081e9308 — S705 CM4 image, flash 0x081e9308, 22 bytes.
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
 *   b.w ext_081e5fb4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5fb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6370(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e9308(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp10 = 0;
    uint32_t r5 = sp10;
    uint32_t r4 = a3;
    uint32_t r0 = ext_081e6370(a0, a1, a2, a3);
    uint32_t r2 = r5;
    uint32_t r1 = r4;
    return ext_081e5fb4(r0, r1, r2, a3);
}
