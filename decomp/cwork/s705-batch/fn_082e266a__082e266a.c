/*
 * fn_082e266a — S705 CM4 image, flash 0x082e266a, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082ccfac
 *   cbz r0, .L82e267c_082e266a
 *   ldrb.w r0, [r0, #0x261]
 *   ubfx.w r0, r0, #3, #2
 * .L82e267a_082e266a:
 *   pop {r3, pc}
 * .L82e267c_082e266a:
 *   movs r0, #0xff
 *   b .L82e267a_082e266a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ccfac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e266a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082ccfac(a0, a1, a2, a3);
    if (r0 == 0) {
        r0 = 0xff;
    } else {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x261);
        r0 = (r0 >> 3) & 3u;
    }
    return r0;
}
