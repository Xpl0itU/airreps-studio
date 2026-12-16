/*
 * fn_081fd640 — S705 CM4 image, flash 0x081fd640, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r0, #0xe
 *   ldr r5, [r4, #0x6c]
 *   bl ext_081fd578
 *   ldrb.w r0, [r4, #0x68]
 *   cbz r0, .L81fd65a_081fd640
 *   mov r3, r5
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 * .L81fd65a_081fd640:
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423219c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423219cu;
    uint32_t r0 = 0xe;
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x6c);
    r0 = ext_081fd578(r0, a1, a2, a3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x68);
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = r5;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, r3);
}
