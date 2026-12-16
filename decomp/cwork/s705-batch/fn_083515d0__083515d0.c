/*
 * fn_083515d0 — S705 CM4 image, flash 0x083515d0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldrb r1, [r0, #0x10]
 *   bl ext_0835155a
 *   ldr.w r2, [r4, #0x130]
 *   movs r3, #1
 *   lsl.w r0, r3, r0
 *   ldrh r3, [r2]
 *   orrs r0, r3
 *   strh r0, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835155a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083515d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    a1 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    (void)ext_0835155a(a0, a1, a2, a3);
    a2 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x130);
    a3 = 1;
    a0 = a3 << (a0 & 0xff);
    a3 = *(uint16_t *)(uintptr_t)a2;
    a0 = a0 | a3;
    *(uint16_t *)(uintptr_t)a2 = (uint16_t)a0;
    return a0;
}
