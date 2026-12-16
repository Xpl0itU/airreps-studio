/*
 * fn_082cbf6c — S705 CM4 image, flash 0x082cbf6c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3]
 *   cbz r2, .L82cbf76_082cbf6c
 *   subs r2, #1
 *   strb r2, [r3]
 *   .L82cbf76_082cbf6c:
 *   ldrb r3, [r3]
 *   ldr r1, [pc, #0xc]
 *   movs r2, #1
 *   movs r0, #0
 *   b.w ext_081fd324
 *   .word 0x14242a86  @ pool +0x18
 *   .word 0x06059d37  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cbf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r3 = 0x14242a86;
    r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r2 = r2 - 1;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    }
    r3 = *(uint8_t *)(uintptr_t)r3;
    r1 = 0x06059d37;
    r2 = 1;
    r0 = 0;
    return ext_081fd324(r0, r1, r2, r3);
}
