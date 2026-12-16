/*
 * fn_081fb210 — S705 CM4 image, flash 0x081fb210, 28 bytes.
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
    uint32_t r3 = 8u - a3;
    uint32_t r4 = 0;
    uint32_t r5, r6;
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t carry;
    uint64_t sum;

    r3 <<= 3;
    r3 += 1;
    r5 = 0xcc;
    sum = (uint64_t)r3 + r5;
    r3 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);

    switch (r3 & ~1u) {
    case 0xcc:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t lhs = r5;
            r5 = lhs - r6;
            carry = ((uint64_t)lhs >= (uint64_t)r6) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xd4:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xdc:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xe4:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xec:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xf4:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0xfc:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0x104:
        r5 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        r6 = *(uint32_t *)(uintptr_t)r2;
        r2 += 4;
        {
            uint32_t borrow = carry ? 0u : 1u;
            uint32_t lhs = r5;
            r5 = lhs - r6 - borrow;
            carry = ((uint64_t)lhs >= (uint64_t)r6 + borrow) ? 1u : 0u;
        }
        *(uint32_t *)(uintptr_t)r0 = r5;
        r0 += 4;
        /* fall through */
    case 0x10c:
        sum = (uint64_t)r4 + r4 + carry;
        r4 = (uint32_t)sum;
        carry = (uint32_t)(sum >> 32);
        break;
    default:
        break;
    }

    r0 = (r4 == 0) ? 1u : 0u;
    return r0;
}
