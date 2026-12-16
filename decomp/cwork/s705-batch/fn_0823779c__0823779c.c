/*
 * fn_0823779c — S705 CM4 image, flash 0x0823779c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L82377a4_0823779c
 *   cmp r0, #1
 *   beq .L82377a8_0823779c
 *   bx lr
 * .L82377a4_0823779c:
 *   b.w ext_08237790
 * .L82377a8_0823779c:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3, #1]
 *   cbz r2, .L82377b6_0823779c
 *   ldrsb.w r0, [r3]
 *   b.w ext_08238b8c
 * .L82377b6_0823779c:
 *   bx lr
 *   .word 0x14235ab0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08237790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08238b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823779c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return ext_08237790(a0, a1, a2, a3);
    }
    if (a0 == 1) {
        uint32_t r3 = 0x14235ab0u;
        uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
        if (r2 == 0) {
            return a0;
        }
        uint32_t r0 = (uint32_t)(int32_t)*(int8_t *)(uintptr_t)r3;
        return ext_08238b8c(r0, a1, r2, r3);
    }
    return a0;
}
