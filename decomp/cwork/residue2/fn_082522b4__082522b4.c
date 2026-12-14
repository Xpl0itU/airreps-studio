/*
 * fn_082522b4 — S865 CM4 image, flash 0x082522b4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L82522be_082522b4
 *   adds r1, #3
 *   bic.w r1, r1, #3
 *   add r0, r1
 * .L82522be_082522b4:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082522b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;

    if (a0 != 0) {
        r1 = r1 + 3;
        r1 = r1 & ~3u;
        a0 = a0 + r1;
    }
    return a0;
}
