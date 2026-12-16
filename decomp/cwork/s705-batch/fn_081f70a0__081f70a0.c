/*
 * fn_081f70a0 — S705 CM4 image, flash 0x081f70a0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81f70a6_081f70a0
 *   movs r3, #0
 *   strb r3, [r0, #0x10]
 * .L81f70a6_081f70a0:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f70a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = 0;
    }
    return a0;
}
