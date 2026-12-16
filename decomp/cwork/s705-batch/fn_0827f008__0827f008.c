/*
 * fn_0827f008 — S705 CM4 image, flash 0x0827f008, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_0827ef10
 *   cbz r0, .L827f01c_0827f008
 *   ldr r3, [r0, #0x14]
 *   orrs r3, r4
 *   str r3, [r0, #0x14]
 *   movs r0, #0
 *   .L827f01a_0827f008:
 *   pop {r4, pc}
 *   .L827f01c_0827f008:
 *   ldr r0, [pc, #0]
 *   b .L827f01a_0827f008
 *   .word 0x04000002  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827ef10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f008(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0827ef10(a0, a1, a2, a3);
    uint32_t r3;
    if (r0 == 0) {
        return 0x04000002u;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14);
    r3 = r3 | r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r3;
    return 0;
}
