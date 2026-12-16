/*
 * fn_081fd09c — S705 CM4 image, flash 0x081fd09c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb r4, [r0, #4]
 *   cmp r4, #0x20
 *   bne .L81fd0b0_081fd09c
 *   ldrb r2, [r0, #0x10]
 *   ldr r1, [r0, #0xc]
 *   movs r3, #0
 *   mov r0, r4
 *   bl ext_081fcf8c
 * .L81fd0b0_081fd09c:
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcf8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd09c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r4 == 0x20) {
        uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
        uint32_t r3 = 0;
        uint32_t r0 = r4;
        (void)ext_081fcf8c(r0, r1, r2, r3);
    }
    return 0;
}
