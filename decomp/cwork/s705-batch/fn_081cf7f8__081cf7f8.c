/*
 * fn_081cf7f8 — S705 CM4 image, flash 0x081cf7f8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr.w r5, [r1, #0xac]
 *   bl ext_081cf6dc
 *   movs r0, #0
 *   strb r0, [r5, #2]
 *   strb r0, [r5, #3]
 *   movs r3, #0x16
 *   strb.w r3, [r1, #0xc0]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf6dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf7f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0xac);
    (void)ext_081cf6dc(a0, a1, a2, a3);
    uint32_t r0 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 2) = (uint8_t)r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 3) = (uint8_t)r0;
    uint32_t r3 = 0x16;
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0xc0) = (uint8_t)r3;
    return r0;
}
