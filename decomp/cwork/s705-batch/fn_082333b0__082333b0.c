/*
 * fn_082333b0 — S705 CM4 image, flash 0x082333b0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [r4]
 *   cbz r0, .L82333c8_082333b0
 *   bl ext_081e2a10
 *   ldr r3, [pc, #0x10]
 *   ldrb r0, [r3]
 *   bl ext_081e2810
 *   movs r3, #0
 *   str r3, [r4]
 * .L82333c8_082333b0:
 *   pop {r4, pc}
 *   .word 0x142358c8  @ pool +0x1c
 *   .word 0x142358cc  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2a10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082333b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142358c8;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    if (r0 == 0)
        goto L82333c8_082333b0;
    r0 = ext_081e2a10(r0, a1, a2, a3);
    uint32_t r3 = 0x142358cc;
    r0 = *(uint8_t *)(uintptr_t)r3;
    r0 = ext_081e2810(r0, a1, a2, a3);
    r3 = 0;
    *(uint32_t *)(uintptr_t)r4 = r3;
L82333c8_082333b0:
    return r0;
}
