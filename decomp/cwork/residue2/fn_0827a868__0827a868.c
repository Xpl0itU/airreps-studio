/*
 * fn_0827a868 — S865 CM4 image, flash 0x0827a868, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0xc]
 *   ldrh.w r3, [r3, #0x40]
 *   ands.w r0, r3, #0x4000
 *   itt ne
 *   mvnne r3, r3
 *   ubfxne.w r0, r3, #0xf, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827a868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r0;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x40);
    r0 = r3 & 0x4000u;
    if (r0 != 0) {
        r3 = ~r3; /* mvnne r3, r3 */
        r0 = (r3 >> 0xf) & 1u; /* ubfxne.w r0, r3, #0xf, #1 */
    }
    return r0;
}
