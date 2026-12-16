/*
 * fn_08239268 — S705 CM4 image, flash 0x08239268, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8239276_08239268
 *   movs r3, #0
 *   strb.w r3, [r0, #0x34]
 *   str r3, [r0, #0x3c]
 *   mov r0, r3
 *   bx lr
 * .L8239276_08239268:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239268(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u)
        return 0xffffffffu;
    uint32_t r3 = 0u;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x34) = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x3c) = r3;
    return 0u;
}
