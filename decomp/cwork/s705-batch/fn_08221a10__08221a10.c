/*
 * fn_08221a10 — S705 CM4 image, flash 0x08221a10, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0xc]
 *   movs r0, #2
 *   mov r1, r4
 *   bl ext_0821e618
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14234bd8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e618(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14234bd8;
    (void)ext_0821e618(2, r4, a2, a3);
    return r4;
}
