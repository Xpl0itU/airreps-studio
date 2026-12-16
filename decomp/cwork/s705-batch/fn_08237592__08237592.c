/*
 * fn_08237592 — S705 CM4 image, flash 0x08237592, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #6
 *   bl ext_081d97f4
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d97f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237592(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    (void)ext_081d97f4(6, r1, r2, a3);
    return 0;
}
