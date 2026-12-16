/*
 * fn_08222188 — S705 CM4 image, flash 0x08222188, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08222cc4
 *   cbz r0, .L8222192_08222188
 *   ldr r0, [r0, #0xc]
 * .L8222192_08222188:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222cc4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08222188(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08222cc4(a0, a1, a2, a3);
    if (r0 == 0) {
        goto L8222192_08222188;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
L8222192_08222188:
    return r0;
}
