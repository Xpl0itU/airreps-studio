/*
 * fn_0827154c — S705 CM4 image, flash 0x0827154c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f548
 *   cbz r4, .L827155e_0827154c
 *   mov r0, r4
 *   bl ext_08271534
 *   mov r4, r0
 * .L827155e_0827154c:
 *   bl ext_0827f564
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827154c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0827f548(a0, a1, a2, a3);
    if (r4 != 0) {
        r0 = ext_08271534(r4, a1, a2, a3);
        r4 = r0;
    }
    (void)ext_0827f564(r0, a1, a2, a3);
    return r4;
}
