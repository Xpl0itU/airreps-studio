/*
 * fn_0831bbaa — S865 CM4 image, flash 0x0831bbaa, 14 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   lsls r2, r0, #0x14
 *   cmp r3, #0xfd
 *   ldrh r1, [r0, r4]
 *   movs r2, #0xff
 *   ldrh r0, [r0, r4]
 *   pop {r0, r1, r2, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0831bbaa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0; /* r4 on entry, not an argument */
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    /* push {r0, r1, r2, r3, r4, r5, r6, r7, lr} keeps the entry registers */
    r2 = a0 << 0x14; /* lsls r2, r0, #0x14 */
    (void)a3; /* cmp r3, #0xfd — flags only, result discarded */
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + r4);
    r2 = 0xff;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + r4);

    /* pop {r0, r1, r2, r3, r4, r5, r6, r7, pc} restores r0 and returns */
    (void)r0;
    (void)r1;
    (void)r2;
    return a0;
}
