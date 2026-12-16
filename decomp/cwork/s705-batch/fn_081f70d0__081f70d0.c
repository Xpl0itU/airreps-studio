/*
 * fn_081f70d0 — S705 CM4 image, flash 0x081f70d0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   mov r1, r0
 *   ldr r0, [r3]
 *   cbz r0, .L81f70de_081f70d0
 *   adds r0, #0xc8
 *   b.w ext_081ecf8e
 * .L81f70de_081f70d0:
 *   movs r0, #1
 *   bx lr
 *   .word 0x142316cc  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecf8e(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f70d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142316cc;
    if (r0 != 0) {
        r0 += 0xc8;
        return ext_081ecf8e(r0, r1, a2, a3);
    }
    return 1;
}
