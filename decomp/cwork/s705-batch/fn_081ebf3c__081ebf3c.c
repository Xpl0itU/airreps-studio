/*
 * fn_081ebf3c — S705 CM4 image, flash 0x081ebf3c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   uxtb r0, r0
 *   bl ext_081ebeb0
 *   cbz r0, .L81ebf56_081ebf3c
 *   ldr r0, [r0, #0x20]
 * .L81ebf4a_081ebf3c:
 *   cbz r0, .L81ebf56_081ebf3c
 *   ldr r3, [r0, #8]
 *   cmp r3, r1
 *   beq .L81ebf56_081ebf3c
 *   ldr r0, [r0]
 *   b .L81ebf4a_081ebf3c
 * .L81ebf56_081ebf3c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebeb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebf3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = ext_081ebeb0(a0 & 0xff, r1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
        for (;;) {
            if (r0 == 0) {
                break;
            }
            uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
            if (r3 == r1) {
                break;
            }
            r0 = *(uint32_t *)(uintptr_t)r0;
        }
    }
    return r0;
}
