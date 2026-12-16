/*
 * fn_08240420 — S705 CM4 image, flash 0x08240420, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   movs r2, #0x18
 *   movs r1, #0
 *   mov r0, r4
 *   bl ext_08262838
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423a3e0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08240420(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a3e0u;
    (void)ext_08262838(r4, 0, 0x18, a3);
    return r4;
}
