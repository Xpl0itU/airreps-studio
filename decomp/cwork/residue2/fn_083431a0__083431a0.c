/*
 * fn_083431a0 — S865 CM4 image, flash 0x083431a0, 16 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r2, .L83431aa_083431a0
 *   subs r0, r1, r0
 *   str r0, [r2]
 *   movs r0, #0
 *   bx lr
 * .L83431aa_083431a0:
 *   mov.w r0, #-1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083431a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        goto L83431aa_083431a0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = a1 - a0;
    return 0;

L83431aa_083431a0:
    return 0xffffffffu;
}
