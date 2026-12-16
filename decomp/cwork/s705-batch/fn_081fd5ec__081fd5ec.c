/*
 * fn_081fd5ec — S705 CM4 image, flash 0x081fd5ec, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r0, #2
 *   ldr r5, [r4, #0xc]
 *   bl ext_081fd578
 *   ldrb r3, [r4, #8]
 *   cbz r3, .L81fd604_081fd5ec
 *   mov r3, r5
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 * .L81fd604_081fd5ec:
 *   ldr r0, [pc, #4]
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423219c  @ pool +0x1c
 *   .word 0x14207034  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd5ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423219cu;
    uint32_t r0 = 2;
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc);
    r0 = ext_081fd578(r0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 8);
    if (r3 == 0) {
        return 0x14207034u;
    }
    r3 = r5;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, r3);
}
