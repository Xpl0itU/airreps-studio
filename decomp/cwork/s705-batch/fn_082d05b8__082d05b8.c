/*
 * fn_082d05b8 — S705 CM4 image, flash 0x082d05b8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr.w r3, [r0, #0x2ac]
 *   ldr r3, [r3, #8]
 *   ldrh r0, [r3]
 *   bl ext_082a81c4
 *   cbz r0, .L82d05ce_082d05b8
 *   bl ext_082a7ea4
 *   movs r0, #1
 * .L82d05ce_082d05b8:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082a7ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082a81c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d05b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x2ac);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r0 = ext_082a81c4(*(uint16_t *)(uintptr_t)r3, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    (void)ext_082a7ea4(r0, a1, a2, a3);
    return 1;
}
