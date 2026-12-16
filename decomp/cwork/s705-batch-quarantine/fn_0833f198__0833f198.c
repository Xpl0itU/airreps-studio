/*
 * fn_0833f198 — S705 CM4 image, flash 0x0833f198, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, lr
 *   bl ext_0833f048
 *   cbz r0, .L833f1a6_0833f198
 *   str.w r4, [r0, #-0x8]
 * .L833f1a6_0833f198:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f048(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f198(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = (uint32_t)(uintptr_t)__builtin_return_address(0);
    uint32_t r0 = ext_0833f048(a0, a1, a2, a3);
    if (r0 != 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r0 - 0x8) = r4;
    }
    return r0;
}
