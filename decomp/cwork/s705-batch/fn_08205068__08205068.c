/*
 * fn_08205068 — S705 CM4 image, flash 0x08205068, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08204994
 *   ldr r1, [pc, #0x10]
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_08302348
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x06064fdd  @ pool +0x18
 *   .word 0x08330a14  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08204994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08205068(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = ext_08204994(a0, a1, a2, a3);
    (void)ext_08302348(0x08330a14, 0x06064fdd, 1, r3);
    return 0;
}
