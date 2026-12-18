/*
 * fn_081fbd30 — S605 CM4 image, flash 0x081FBD30, 28 bytes.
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
 *   movs r4, #0
 *   adr r5, #0xc
 *   nop
 *   adds r3, r3, r5
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   subs r5, r5, r6
 *   stm r0!, {r5}
 *   bx r3
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   ldm r1!, {r5}
 *   ldm r2!, {r6}
 *   sbcs r5, r6
 *   stm r0!, {r5}
 *   adcs r4, r4
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbd30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0u;
    uint32_t r5 = 0u;
    uint32_t r6 = 0u;
    uint32_t carry;
    uint32_t off;
    uint32_t n;
    uint32_t i;
    uint32_t borrow;
    uint64_t sub;
    uint32_t tmp;
    uint32_t clz;

    r3 = 8u - r3;
    r3 = r3 << 3;
    off = r3;
    r3 = r3 + 1u;
    r4 = 0u;

    r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
    r1 += 4u;
    r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
    r2 += 4u;
    carry = (r5 >= r6) ? 1u : 0u;
    r5 = r5 - r6;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
    r0 += 4u;

    if (off == 72u) {
        return r0;
    }

    if (off <= 64u) {
        n = (64u - off) >> 3;
        for (i = 0u; i < n; i++) {
            r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
            r1 += 4u;
            r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
            r2 += 4u;
            borrow = carry ? 0u : 1u;
            sub = (uint64_t)r6 + (uint64_t)borrow;
            carry = ((uint64_t)r5 >= sub) ? 1u : 0u;
            r5 = (uint32_t)((uint64_t)r5 - sub);
            *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
            r0 += 4u;
        }

        r4 = r4 + r4 + carry;
        tmp = r4;
        clz = 0u;
        if (tmp == 0u) {
            clz = 32u;
        } else {
            while ((tmp & 0x80000000u) == 0u) {
                tmp = tmp << 1;
                clz = clz + 1u;
            }
        }
        r0 = clz >> 5;
        return r0;
    }

    return r0;
}
