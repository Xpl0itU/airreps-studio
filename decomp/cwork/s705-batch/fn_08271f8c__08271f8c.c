/*
 * fn_08271f8c — S705 CM4 image, flash 0x08271f8c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271eac
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271eac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08271f8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08271eac(a0, a1, a2, a3);
    return 0;
}
