/*
 * fn_08359340 — S705 CM4 image, flash 0x08359340, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r1
 *   ldrd.w r0, r1, [r0]
 *   adds r0, r0, r3
 *   adc.w r1, r1, #0
 *   strd.w r0, r1, [r2]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08359340(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint64_t sum = (uint64_t)r0 + (uint64_t)r3;
    r0 = (uint32_t)sum;
    r1 = r1 + (uint32_t)(sum >> 32);
    *(uint32_t *)(uintptr_t)a2 = r0;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r1;
    return r0;
}
