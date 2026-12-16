/*
 * fn_0826b9de — S705 CM4 image, flash 0x0826b9de, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #1
 *   mov r4, r1
 *   bl ext_0826b9a4
 *   cbz r0, .L826b9f4_0826b9de
 *   ldrh r1, [r0]
 *   ldr r3, [r0, #8]
 *   subs r4, r4, r1
 *   ldr.w r0, [r3, r4, lsl #2]
 * .L826b9f4_0826b9de:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826b9a4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826b9de(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_0826b9a4(a0, a1, 1, a3);

    if (r0 != 0) {
        uint32_t r1 = *(uint16_t *)(uintptr_t)r0;
        uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
        r4 = r4 - r1;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r4 << 2));
    }
    return r0;
}
