/*
 * fn_081fb1b0 — S705 CM4 image, flash 0x081FB1B0, 28 bytes.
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

uint32_t fn_081fb1b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t carry;
    uint64_t sum;

    r3 = 8u - a3;
    r3 <<= 3;
    r3 += 1;
    r4 = a0;
    r0 = 0;
    r5 = 0x1ccu;
    r3 = r3 + r5;

    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

    switch (r3 & ~1u) {
    case 0x1ccu: goto L1cc;
    case 0x1d4u: goto L1d4;
    case 0x1dcu: goto L1dc;
    case 0x1e4u: goto L1e4;
    case 0x1ecu: goto L1ec;
    case 0x1f4u: goto L1f4;
    case 0x1fcu: goto L1fc;
    case 0x204u: goto L204;
    case 0x20cu: goto L20c;
    default: goto Lret;
    }

L1cc:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1d4:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1dc:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1e4:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1ec:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1f4:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L1fc:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L204:
    r5 = *(uint32_t *)(uintptr_t)r1;
    r1 += 4;
    r6 = *(uint32_t *)(uintptr_t)r2;
    r2 += 4;
    sum = (uint64_t)r5 + (uint64_t)r6 + (uint64_t)carry;
    r5 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)r4 = r5;
    r4 += 4;

L20c:
    sum = (uint64_t)r0 + (uint64_t)r0 + (uint64_t)carry;
    r0 = (uint32_t)sum;
    carry = (uint32_t)(sum >> 32);

Lret:
    return r0;
}
