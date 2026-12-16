/*
 * fn_0825cdc0 — S705 CM4 image, flash 0x0825cdc0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   push {r3, lr}
 *   bne .L825cdd8_0825cdc0
 *   cbz r2, .L825cdd8_0825cdc0
 *   cbz r3, .L825cdd8_0825cdc0
 *   ldrb r3, [r2]
 *   cmp r3, #1
 *   bne .L825cdd8_0825cdc0
 *   ldrb r3, [r2, #1]
 *   cbnz r3, .L825cdd8_0825cdc0
 *   bl ext_0825cd48
 *   .L825cdd8_0825cdc0:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825cd48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825cdc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 1 && a2 != 0 && a3 != 0) {
        uint32_t r3 = *(uint8_t *)(uintptr_t)a2;
        if (r3 == 1) {
            r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 1);
            if (r3 == 0) {
                (void)ext_0825cd48(a0, a1, a2, r3);
            }
        }
    }
    return 0;
}
