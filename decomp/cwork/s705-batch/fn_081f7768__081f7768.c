/*
 * fn_081f7768 — S705 CM4 image, flash 0x081f7768, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r0, .L81f7772_081f7768
 *   cbz r1, .L81f7776_081f7768
 * .L81f776e_081f7768:
 *   movs r0, #3
 *   b .L81f7782_081f7768
 * .L81f7772_081f7768:
 *   cmp r1, #0
 *   beq .L81f776e_081f7768
 * .L81f7776_081f7768:
 *   bl ext_081f7680
 *   movs r3, #0
 *   cbz r0, .L81f7782_081f7768
 *   strb r3, [r0]
 *   mov r0, r3
 * .L81f7782_081f7768:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7680(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7768(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    if (r0 == 0) {
        if (r1 == 0) {
            goto L81f7776_081f7768;
        }
        goto L81f776e_081f7768;
    }
    if (r1 == 0) {
        goto L81f776e_081f7768;
    }
L81f7776_081f7768:
    r0 = ext_081f7680(r0, r1, a2, a3);
    uint32_t r3 = 0;
    if (r0 == 0) {
        return r0;
    }
    *(uint8_t *)(uintptr_t)r0 = (uint8_t)r3;
    r0 = r3;
    return r0;
L81f776e_081f7768:
    return 3;
}
