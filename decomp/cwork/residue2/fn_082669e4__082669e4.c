/*
 * fn_082669e4 — S865 CM4 image, flash 0x082669e4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r3, #-0x5e000000
 *   ldr r0, [r3, #8]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082669e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (uint32_t)-0x5e000000; /* 0xa2000000 */

    return *(uint32_t *)(uintptr_t)(r3 + 8u);
}
