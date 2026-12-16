/*
 * fn_0835c164 — S705 CM4 image, flash 0x0835c164, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0, #0x1c]
 *   bl ext_0835ea20
 *   ldr r0, [r4, #0x18]
 *   bl ext_0833f9a8
 *   movs r3, #0
 *   strd.w r3, r3, [r4, #0x18]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f9a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea20(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_0835ea20(*(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c), a1, a2, a3);
    uint32_t r0 = ext_0833f9a8(*(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x18), a1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x18) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = 0;
    return r0;
}
