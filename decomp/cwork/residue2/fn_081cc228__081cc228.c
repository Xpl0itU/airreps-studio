/*
 * fn_081cc228 — S865 CM4 image, flash 0x081cc228, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   strb r3, [r0, #0xc]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc228(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint8_t)r3;
    return a0;
}
