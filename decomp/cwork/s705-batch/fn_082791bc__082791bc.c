/*
 * fn_082791bc — S705 CM4 image, flash 0x082791bc, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   movs r1, #7
 *   movs r2, #0
 *   bl ext_0827a302
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827a302(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082791bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0827a302(a2, 7, 0, a3);
    return 0;
}
