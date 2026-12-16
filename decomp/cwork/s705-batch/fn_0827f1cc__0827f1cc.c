/*
 * fn_0827f1cc — S705 CM4 image, flash 0x0827f1cc, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f1b4
 *   cbz r0, .L827f1de_0827f1cc
 *   ldrh r0, [r4, #0xe]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 * .L827f1de_0827f1cc:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827f1b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f1cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0827f1b4(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    {
        uint32_t v = (uint32_t)*(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0xe);
        uint32_t c = 0;
        for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
            c++;
        }
        return c >> 5;
    }
}
