/*
 * fn_0824dc5c — S705 CM4 image, flash 0x0824dc5c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x12
 *   movs r0, #1
 *   bl ext_082407d4
 *   ldr r3, [pc, #0x14]
 *   ldrh r1, [r3]
 *   cbz r1, .L824dc78_0824dc5c
 *   pop.w {r3, lr}
 *   movs r2, #0
 *   movs r0, #0xb
 *   b.w ext_08253684
 * .L824dc78_0824dc5c:
 *   pop {r3, pc}
 *   .word 0x1423ab34  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253684(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824dc5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t res = ext_082407d4(1, 0x12, a2, a3);
    uint16_t r1 = *(uint16_t *)(uintptr_t)0x1423ab34;
    if (r1 != 0) {
        return ext_08253684(0xb, r1, 0, a3);
    }
    return res;
}
