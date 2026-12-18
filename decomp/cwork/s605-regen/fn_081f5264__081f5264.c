/*
 * fn_081f5264 — S605 CM4 image, flash 0x081F5264, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r0, .L81f527e_081f5264
 *   ldr r1, [r0, #4]
 *   ldrb r0, [r0, #2]
 *   bl ext_081f5070
 *   ldr r0, [r4, #4]
 *   cbz r0, .L81f527e_081f5264
 *   bl ext_081ed144
 *   movs r3, #0
 *   str r3, [r4, #4]
 * .L81f527e_081f5264:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed144(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f5070(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;

    r4 = r0;
    if (r0 == 0) {
        goto L81f527e_081f5264;
    }
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 2);
    r0 = ext_081f5070(r0, r1, r2, r3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    if (r0 == 0) {
        goto L81f527e_081f5264;
    }
    r0 = ext_081ed144(r0, r1, r2, r3);
    r3 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
L81f527e_081f5264:
    return r0;
}
