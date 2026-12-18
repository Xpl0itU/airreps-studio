/*
 * fn_08342594 — S605 CM4 image, flash 0x08342594, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x10]
 *   mov r4, lr
 *   bl ext_08342d08
 *   cbz r0, .L83425a4_08342594
 *   str.w r4, [r0, #-0x8]
 *   .L83425a4_08342594:
 *   pop {r4, pc}
 *   .word 0x142415bc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342d08(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08342594(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t lr = 0xFFFFFFFFu;
    uint32_t r4 = 0;
    uint32_t r0 = 0x142415bcu;

    r4 = lr;
    r0 = ext_08342d08(r0, a1, a2, a3);
    if (r0 != 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0x8) = r4;
    }
    return r0;
}
