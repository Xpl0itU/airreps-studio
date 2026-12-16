/*
 * fn_08272d98 — S705 CM4 image, flash 0x08272d98, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271534
 *   cbz r0, .L8272dae_08272d98
 *   ldrb.w r0, [r0, #0x20]
 *   subs r0, #1
 *   cmp r0, #3
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 * .L8272dae_08272d98:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08272d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08271534(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
        r0 -= 1;
        r0 = (r0 > 3u) ? 0u : 1u;
    }
    return r0;
}
