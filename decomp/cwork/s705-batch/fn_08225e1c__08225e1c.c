/*
 * fn_08225e1c — S705 CM4 image, flash 0x08225e1c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8225e26_08225e1c
 *   mov.w r1, #-1
 *   b.w ext_08302388
 *   .L8225e26_08225e1c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302388(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08225e1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return a0;
    return ext_08302388(a0, 0xffffffffu, a2, a3);
}
