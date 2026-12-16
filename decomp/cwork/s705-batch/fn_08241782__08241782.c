/*
 * fn_08241782 — S705 CM4 image, flash 0x08241782, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082423ac
 *   cbz r0, .L8241790_08241782
 *   uxth r0, r0
 *   bl ext_08241d40
 * .L8241790_08241782:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08241d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082423ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241782(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082423ac(a0, a1, a2, a3);
    if (r0 != 0) {
        r0 &= 0xffffu;
        (void)ext_08241d40(r0, a1, a2, a3);
    }
    return 0;
}
