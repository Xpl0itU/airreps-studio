/*
 * fn_081fbcd0 — S605 CM4 image, flash 0x081FBCD0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   rsb.w r3, r3, #8
 *   lsls r3, r3, #3
 *   push {r4, r5, r6, lr}
 *   adds r3, #1
 *   mov r4, r0
 *   movs r0, #0
 *   adr r5, #0xc
 *   adds r3, r3, r5
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adds r5, r5, r6
 *   stm r4!, {r5}
 *   bx r3
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   adcs r5, r6
 *   stm r4!, {r5}
 *   adcs r0, r0
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbcd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0u;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 0u;
    uint32_t r4 = 0u;
    uint32_t r5 = 0u;
    uint32_t r6 = 0u;
    uint32_t carry;
    uint64_t sum;
    uint32_t i;

    r3 = 8u - a3;
    r3 = r3 << 3;
    r4 = a0;
    r0 = 0u;
    r3 = r3 + 1u;
    r5 = 0x081fbcecu;
    r3 = r3 + r5;

    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 = r1 + 4u;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 = r2 + 4u;
    sum = (uint64_t)r5 + (uint64_t)r6;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 = r4 + 4u;

    for (i = 0u; i < a3; i++) {
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 = r1 + 4u;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 = r2 + 4u;
        sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
        r5 = (uint32_t)sum;
        carry = (uint32_t)(sum >> 32);
        *(uint32_t *)(uintptr_t)r4 = r5;
        r4 = r4 + 4u;
    }

    r0 = carry;
    return r0;
}
