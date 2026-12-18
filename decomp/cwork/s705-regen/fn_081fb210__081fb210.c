/*
 * fn_081fb210 — S705 CM4 image, flash 0x081FB210, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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
 *   adcs r4, r4
 *   clz.w r0, r4
 *   lsrs r0, r0, #5
 *   pop {r4, r5, r6, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb210(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = 8u - a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t carry = 0;

    r3 <<= 3;
    r3 += 1u;
    r5 = 0x081fb22cu;
    r3 = r3 + r5;

    r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
    r1 += 4u;
    r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
    r2 += 4u;
    carry = (r5 >= r6) ? 1u : 0u;
    r5 = r5 - r6;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
    r0 += 4u;

    switch (r3 & ~1u) {
    case 0x081fb22cu:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb234u:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb23cu:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb244u:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb24cu:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb254u:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb25cu:
        r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r1);
        r1 += 4u;
        r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r2);
        r2 += 4u;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)((uint8_t *)(uintptr_t)r0) = r5;
        r0 += 4u;
    case 0x081fb264u: {
        uint64_t sum = (uint64_t)r4 + r4 + carry;
        uint32_t v;
        uint32_t n = 0;
        r4 = (uint32_t)sum;
        carry = (uint32_t)(sum >> 32);
        v = r4;
        if (v == 0u) {
            n = 32u;
        } else {
            while ((v & 0x80000000u) == 0u) {
                v <<= 1;
                n++;
            }
        }
        r0 = n >> 5;
        return r0;
    }
    case 0x081fb26cu:
        return r0;
    default:
        break;
    }
    return r0;
}
