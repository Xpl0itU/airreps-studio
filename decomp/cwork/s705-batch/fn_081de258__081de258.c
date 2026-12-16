/*
 * fn_081de258 — S705 CM4 image, flash 0x081de258, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldrb r3, [r4]
 *   cbnz r3, .L81de26e_081de258
 *   movw.w r1, #0x103
 *   movs r0, #2
 *   bl ext_081de250
 *   movs r3, #1
 *   strb r3, [r4]
 * .L81de26e_081de258:
 *   pop {r4, pc}
 *   .word 0x1420abed  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de250(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de258(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1420abed;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 != 0) {
        return a0;
    }
    uint32_t r0 = ext_081de250(2, 0x103, a2, a3);
    r3 = 1;
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    return r0;
}
