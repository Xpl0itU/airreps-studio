/*
 * fn_08261e38 — S705 CM4 image, flash 0x08261e38, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbnz r3, .L8261e48_08261e38
 *   ldr r1, [pc, #8]
 *   movs r2, #6
 *   bl ext_08301508
 *   .L8261e48_08261e38:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14240020  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261e38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r3 = r0;
    r0 = r1;
    if (r3 == 0) {
        r1 = 0x14240020;
        r2 = 6;
        (void)ext_08301508(r0, r1, r2, r3);
    }
    return 0;
}
