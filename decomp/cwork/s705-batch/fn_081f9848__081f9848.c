/*
 * fn_081f9848 — S705 CM4 image, flash 0x081f9848, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldrb r3, [r4]
 *   cbnz r3, .L81f985e_081f9848
 *   ldr r1, [pc, #0x10]
 *   movs r0, #0x36
 *   bl ext_0820c750
 *   cbnz r0, .L81f985e_081f9848
 *   movs r3, #1
 *   strb r3, [r4]
 * .L81f985e_081f9848:
 *   pop {r4, pc}
 *   .word 0x1423172b  @ pool +0x18
 *   .word 0x081f93e9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c750(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f9848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423172b;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 != 0) {
        return a0;
    }
    uint32_t r1 = 0x081f93e9;
    uint32_t r0 = ext_0820c750(0x36, r1, a2, a3);
    if (r0 != 0) {
        return r0;
    }
    *(uint8_t *)(uintptr_t)r4 = 1;
    return r0;
}
