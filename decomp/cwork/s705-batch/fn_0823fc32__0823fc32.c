/*
 * fn_0823fc32 — S705 CM4 image, flash 0x0823fc32, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 * .L823fc34_0823fc32:
 *   cbnz r3, .L823fc38_0823fc32
 *   bx lr
 * .L823fc38_0823fc32:
 *   ldr r3, [r3, #0x20]
 *   b .L823fc34_0823fc32
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823fc32(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
L823fc34_0823fc32:
    if (r3 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
        goto L823fc34_0823fc32;
    }
    return a0;
}
