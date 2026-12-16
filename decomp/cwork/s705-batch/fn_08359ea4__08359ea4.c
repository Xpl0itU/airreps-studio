/*
 * fn_08359ea4 — S705 CM4 image, flash 0x08359ea4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   bl ext_0835a544
 *   cbz r0, .L8359ebe_08359ea4
 *   ldrh r2, [r0]
 *   movs r1, #0x1b
 *   strb r1, [r0, r2]
 *   movs r1, #7
 *   bl ext_08356fc8
 *   movs r0, #1
 *   .L8359ebe_08359ea4:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835a544(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08359ea4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r2 = 1;
    r1 = 0;
    r0 = ext_0835a544(r0, r1, r2, r3);
    if (r0 == 0) {
        return r0;
    }
    r2 = *(uint16_t *)(uintptr_t)r0;
    r1 = 0x1b;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r2) = (uint8_t)r1;
    r1 = 7;
    r0 = ext_08356fc8(r0, r1, r2, r3);
    r0 = 1;
    return r0;
}
