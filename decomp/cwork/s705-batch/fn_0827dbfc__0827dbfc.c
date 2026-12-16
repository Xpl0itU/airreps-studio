/*
 * fn_0827dbfc — S705 CM4 image, flash 0x0827dbfc, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   mov r3, r0
 * .L827dc02_0827dbfc:
 *   mov r0, r4
 *   ldr r4, [r4]
 *   cbz r4, .L827dc16_0827dbfc
 *   ldrh r2, [r4, #4]
 *   cmp r2, r3
 *   bne .L827dc02_0827dbfc
 *   cbz r1, .L827dc16_0827dbfc
 *   movs r1, #0
 *   bl ext_0827e132
 * .L827dc16_0827dbfc:
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14241064  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e132(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827dbfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = 0x14241064;
    uint32_t r0 = a0;
    uint32_t r2 = 0;
    for (;;) {
        r0 = r4;
        r4 = *(uint32_t *)(uintptr_t)r4;
        if (r4 == 0) {
            break;
        }
        r2 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 4);
        if (r2 != r3) {
            continue;
        }
        if (a1 == 0) {
            break;
        }
        a1 = 0;
        (void)ext_0827e132(r0, a1, r2, r3);
        break;
    }
    r0 = r4;
    return r0;
}
