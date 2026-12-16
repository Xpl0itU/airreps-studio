/*
 * fn_081f73f4 — S705 CM4 image, flash 0x081f73f4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r1
 *   mov r4, r0
 *   cbz r0, .L81f7410_081f73f4
 *   movs r2, #0x14
 *   movs r1, #0
 *   bl ext_08262838
 *   movs r3, #0x34
 *   strb r3, [r4]
 *   add.w r3, r4, #0x14
 *   str r5, [r4, #8]
 *   str r3, [r4, #0x10]
 * .L81f7410_081f73f4:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f73f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a0;
    if (r4 != 0) {
        uint32_t r0 = ext_08262838(r4, 0, 0x14, a3);
        *(uint8_t *)(uintptr_t)r4 = 0x34;
        uint32_t r3 = r4 + 0x14;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r5;
        *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = r3;
        return r0;
    }
    return r4;
}
