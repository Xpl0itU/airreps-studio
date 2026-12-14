/*
 * fn_082832d0 — S865 CM4 image, flash 0x082832d0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldr r3, [r4]
 *   cbnz r3, .L82832de_082832d0
 *   bl ext_081fc620
 *   str r0, [r4]
 * .L82832de_082832d0:
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_081fc626
 *   .word 0x142418c0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc626(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082832d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142418c0u; /* ldr r4, [pc, #0x14] — literal pool value */
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;

    if (r3 != 0) {
        goto L82832de_082832d0;
    }
    r3 = ext_081fc620(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r3;

L82832de_082832d0:
    return ext_081fc626(*(uint32_t *)(uintptr_t)r4, a1, a2, a3);
}
