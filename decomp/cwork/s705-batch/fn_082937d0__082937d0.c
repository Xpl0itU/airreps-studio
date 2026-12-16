/*
 * fn_082937d0 — S705 CM4 image, flash 0x082937d0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   subs r3, r0, #1
 *   adds r0, #5
 *   .L82937d6_082937d0:
 *   cmp r3, r0
 *   bne .L82937e4_082937d0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #6
 *   b.w ext_08301508
 *   .L82937e4_082937d0:
 *   ldrb.w r1, [r3, #1]!
 *   strb.w r1, [r2], #1
 *   b .L82937d6_082937d0
 *   .word 0x1424151d  @ pool +0x20
 *   .word 0x14208b43  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082937d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2 = 0x1424151d;
    uint32_t r3 = r0 - 1;
    r0 += 5;
L82937d6_082937d0:
    if (r3 != r0) {
        r3 += 1;
        uint32_t r1 = *(uint8_t *)(uintptr_t)r3;
        *(uint8_t *)(uintptr_t)r2 = (uint8_t)r1;
        r2 += 1;
        goto L82937d6_082937d0;
    }
    return ext_08301508(0x14208b43, 0x1424151d, 6, r3);
}
