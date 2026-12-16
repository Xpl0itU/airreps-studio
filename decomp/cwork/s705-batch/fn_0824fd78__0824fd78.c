/*
 * fn_0824fd78 — S705 CM4 image, flash 0x0824fd78, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cmp r2, r0
 *   beq .L824fd8e_0824fd78
 *   strb r0, [r3]
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3, #4]
 *   cbz r3, .L824fd8e_0824fd78
 *   bl ext_0824fc7c
 * .L824fd8e_0824fd78:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423ab5c  @ pool +0x1c
 *   .word 0x1423ab54  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824fc7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824fd78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ab5c;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != a0) {
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
        uint32_t r3b = 0x1423ab54;
        r3 = *(uint8_t *)(uintptr_t)(r3b + 4);
        if (r3 != 0) {
            (void)ext_0824fc7c(a0, a1, r2, r3);
        }
    }
    return 0;
}
