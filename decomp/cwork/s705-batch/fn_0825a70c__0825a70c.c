/*
 * fn_0825a70c — S705 CM4 image, flash 0x0825a70c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3, #0x40]
 *   cmp r3, r0
 *   bne .L825a718_0825a70c
 *   b.w ext_0825a550
 * .L825a718_0825a70c:
 *   bx lr
 *   .word 0x1423ae38  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825a550(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a70c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x1423ae38 + 0x40);
    if (r3 != a0) {
        return a0;
    }
    return ext_0825a550(a0, a1, a2, a3);
}
