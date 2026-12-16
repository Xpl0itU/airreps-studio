/*
 * fn_081e9f04 — S705 CM4 image, flash 0x081e9f04, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbz r2, .L81e9f12_081e9f04
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81e9f12_081e9f04
 *   blx r3
 * .L81e9f12_081e9f04:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14230860  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e9f04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t *r3 = (uint8_t *)(uintptr_t)0x14230860;
    uint32_t r2 = *(uint8_t *)r3;
    if (r2 != 0) {
        uint32_t target = *(uint32_t *)(r3 + 4);
        if (target != 0) {
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)target)(a0, a1, r2, target);
        }
    }
    return 0;
}
