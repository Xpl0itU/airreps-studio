/*
 * fn_081e57d0 — S705 CM4 image, flash 0x081e57d0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cmp r3, #8
 *   mov r4, r0
 *   bhi .L81e57e2_081e57d0
 *   strb r3, [r0]
 *   .L81e57de_081e57d0:
 *   movs r0, #1
 *   pop {r4, pc}
 *   .L81e57e2_081e57d0:
 *   bl ext_081e5558
 *   strb r0, [r4]
 *   b .L81e57de_081e57d0
 *   .word 0x14206eb0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5558(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e57d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206eb0;
    r3 = *(uint8_t *)(uintptr_t)r3;
    uint32_t r4 = a0;
    if (r3 > 8) {
        uint32_t r0 = ext_081e5558(a0, a1, a2, r3);
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r0;
        return 1;
    }
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    return 1;
}
