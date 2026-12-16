/*
 * fn_082aef98 — S705 CM4 image, flash 0x082aef98, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x3f
 *   push {r4, lr}
 *   mov r4, r0
 *   bls .L82aefaa_082aef98
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #0xd1
 *   bl ext_0826404c
 * .L82aefaa_082aef98:
 *   ldr r0, [pc, #0x10]
 *   subs r4, #1
 *   add.w r0, r0, r4, lsl #3
 *   pop {r4, pc}
 *   .word 0x08327997  @ pool +0x1c
 *   .word 0x0832677d  @ pool +0x20
 *   .word 0x083279b8  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826404c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082aef98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 > 0x3f) {
        uint32_t r1 = 0x08327997;
        uint32_t r0 = 0x0832677d;
        uint32_t r2 = 0xd1;
        (void)ext_0826404c(r0, r1, r2, a3);
    }
    uint32_t r0 = 0x083279b8;
    r4 = r4 - 1;
    r0 = r0 + (r4 << 3);
    return r0;
}
