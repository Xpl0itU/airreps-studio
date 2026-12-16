/*
 * fn_082f9b1c — S705 CM4 image, flash 0x082f9b1c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082f8100
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f8100(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082f9b1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_082f8100(a0, a1, a2, a3);
    return 0;
}
