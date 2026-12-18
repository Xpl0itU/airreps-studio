/*
 * fn_0829d836 — S705 CM4 image, flash 0x0829D836, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrh r3, [r0]
 *   add r3, r0
 *   mov r4, r0
 *   ldrb.w r0, [r3, #-0x3]
 *   bl ext_082ccd28
 *   mov r2, r4
 *   movs r1, #0x42
 *   bl ext_082cd008
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082ccd28(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082cd008(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829d836(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;

    r3 = *(uint16_t *)(uintptr_t)r0;
    r3 = r3 + r0;
    r4 = r0;
    r0 = *(uint8_t *)(uintptr_t)(r3 - 0x3);
    r0 = ext_082ccd28(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x42;
    r0 = ext_082cd008(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}
