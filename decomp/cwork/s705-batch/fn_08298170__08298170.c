/*
 * fn_08298170 — S705 CM4 image, flash 0x08298170, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r1
 *   mov r1, r2
 *   mov r2, r4
 *   mov r5, r3
 *   bl ext_08297846
 *   ldrh r3, [r4]
 *   mov r0, r4
 *   strb r5, [r4, r3]
 *   movs r1, #0
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08297846(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08298170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r1 = a2;
    uint32_t r2 = r4;
    uint32_t r5 = a3;
    (void)ext_08297846(a0, r1, r2, a3);
    uint32_t r3 = *(uint16_t *)(uintptr_t)r4;
    uint32_t r0 = r4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + r3) = (uint8_t)r5;
    r1 = 0;
    r3 = a3;
    return ext_082cd418(r0, r1, r2, r3);
}
