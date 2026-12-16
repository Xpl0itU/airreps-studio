/*
 * fn_08221b20 — S705 CM4 image, flash 0x08221b20, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #8]
 *   bl ext_0821e5bc
 *   ldr r0, [pc, #0]
 *   pop {r3, pc}
 *   .word 0x14234bde  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e5bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08221b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0821e5bc(0x14234bde, a1, a2, a3);
    return 0x14234bde;
}
