/*
 * fn_0829d2a8 — S705 CM4 image, flash 0x0829d2a8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r4, r0
 *   ldrb.w r0, [r3, #-0x3]
 *   bl ext_082ccd28
 *   mov r0, r4
 *   movs r2, #0x1a
 *   movs r1, #0x15
 *   bl ext_0829cef2
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829cef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ccd28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829d2a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    r3 = r3 + a0;
    uint32_t r4 = a0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 3);
    (void)ext_082ccd28(r0, a1, a2, r3);
    (void)ext_0829cef2(r4, 0x15, 0x1a, r3);
    return 0;
}
