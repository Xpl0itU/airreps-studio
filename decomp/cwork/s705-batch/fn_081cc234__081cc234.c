/*
 * fn_081cc234 — S705 CM4 image, flash 0x081cc234, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #3
 *   strb r3, [r0, #0xd]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = 3u;
    return a0;
}
