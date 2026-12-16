/*
 * fn_08239258 — S705 CM4 image, flash 0x08239258, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8239262_08239258
 *   movs r0, #0
 *   str r0, [r1]
 *   str r0, [r2]
 *   bx lr
 * .L8239262_08239258:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239258(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0u)
        return 0xffffffffu;
    *(uint32_t *)(uintptr_t)a1 = 0u;
    *(uint32_t *)(uintptr_t)a2 = 0u;
    return 0u;
}
