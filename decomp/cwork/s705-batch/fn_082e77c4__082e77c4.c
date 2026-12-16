/*
 * fn_082e77c4 — S705 CM4 image, flash 0x082e77c4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x1c]
 *   lsr.w r2, r3, r2
 *   subs r3, r3, r2
 *   cbz r1, .L82e77d6_082e77c4
 *   ldr r1, [r0, #0x20]
 *   add r3, r1
 *   str r3, [r0, #0x20]
 *   mov r3, r2
 * .L82e77d6_082e77c4:
 *   str r3, [r0, #0x1c]
 *   b.w ext_082e7708
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e7708(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e77c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    uint32_t r2 = a2;
    uint32_t r1 = a1;
    r2 = r3 >> r2;
    r3 = r3 - r2;
    if (r1 == 0) {
        goto L82e77d6_082e77c4;
    }
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    r3 = r3 + r1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20) = r3;
    r3 = r2;
L82e77d6_082e77c4:
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c) = r3;
    return ext_082e7708(a0, r1, r2, r3);
}
