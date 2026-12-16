/*
 * fn_082840c4 — S705 CM4 image, flash 0x082840c4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L82840dc_082840c4
 *   bl ext_08284080
 *   movs r3, #0
 *   str r3, [r4, #0x30]
 *   strb.w r3, [r4, #0x34]
 *   strh r3, [r4, #0xc]
 *   strh r3, [r4, #0x10]
 *   strb r3, [r4, #0x1c]
 * .L82840dc_082840c4:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08284080(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082840c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 == 0)
        goto L82840dc_082840c4;
    r0 = ext_08284080(r0, a1, a2, a3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x30) = r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x34) = (uint8_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = (uint8_t)r3;
L82840dc_082840c4:
    return r0;
}
