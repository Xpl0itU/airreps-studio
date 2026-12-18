/*
 * fn_08260164 — S605 CM4 image, flash 0x08260164, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   L8260166_08260164:
 *   bl ext_0822c6f4
 *   b .L8260166_08260164
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822c6f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08260164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    L8260166_08260164:
    (void)ext_0822c6f4(a0, a1, a2, a3);
    goto L8260166_08260164;
}
