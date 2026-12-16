/*
 * fn_083357e8 — S705 CM4 image, flash 0x083357e8, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08337054
 *   ldr r4, [r4, #0x38]
 *   bl ext_083370cc
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08337054(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083370cc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083357e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r4 = a0;
    r0 = ext_08337054(r0, a1, a2, a3);
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x38);
    r0 = ext_083370cc(r0, a1, a2, a3);
    uint32_t c = 0;
    if (r4 == 0) {
        c = 32;
    } else {
        uint32_t v = r4;
        while ((v & 0x80000000u) == 0) {
            c++;
            v <<= 1;
        }
    }
    return c >> 5;
}
