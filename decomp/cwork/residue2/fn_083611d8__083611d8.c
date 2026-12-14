/*
 * fn_083611d8 — S865 CM4 image, flash 0x083611d8, 22 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r0, r4, [r0]
 *   mov r3, r1
 *   umull.w r0, r1, r0, r1
 *   mla.w r1, r3, r4, r1
 *   strd.w r0, r1, [r2]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_083611d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r3 = a1;
    uint32_t r1 = a1;
    uint64_t prod;

    prod = (uint64_t)r0 * (uint64_t)r1; /* umull.w r0, r1, r0, r1 */
    r0 = (uint32_t)prod;
    r1 = (uint32_t)(prod >> 32);
    r1 = r3 * r4 + r1; /* mla.w r1, r3, r4, r1 */
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r1;
    return r0;
}
