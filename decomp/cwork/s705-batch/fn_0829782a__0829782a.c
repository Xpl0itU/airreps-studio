/*
 * fn_0829782a — S705 CM4 image, flash 0x0829782a, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   mov r4, r1
 *   add.w r0, r2, #0xc
 *   movs r1, #2
 *   bl ext_08301408
 *   cbz r0, .L8297844_0829782a
 *   movs r3, #0xc
 *   strh r3, [r0]
 *   strb r5, [r0, #0xa]
 *   strb r4, [r0, #0xb]
 * .L8297844_0829782a:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301408(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829782a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301408(a2 + 0xc, 2, a2, a3);
    if (r0 != 0) {
        *(uint16_t *)(uintptr_t)r0 = 0xc;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xa) = (uint8_t)a0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0xb) = (uint8_t)a1;
    }
    return r0;
}
