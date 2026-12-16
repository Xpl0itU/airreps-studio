/*
 * fn_08241770 — S705 CM4 image, flash 0x08241770, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08242264
 *   cbz r0, .L824177e_08241770
 *   uxth r0, r0
 *   bl ext_08241d40
 * .L824177e_08241770:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08242264(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241770(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08242264(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 &= 0xffffu;
        (void)ext_08241d40(r0, a1, a2, a3);
    }
    return 0;
}
