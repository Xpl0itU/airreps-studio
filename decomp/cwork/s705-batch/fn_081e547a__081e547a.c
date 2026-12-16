/*
 * fn_081e547a — S705 CM4 image, flash 0x081e547a, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #0
 *   bl ext_08300f68
 *   subs r3, r0, #4
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08300f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e547a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08300f68(0, a1, a2, a3);
    uint32_t r3 = r0 - 4;
    uint32_t tmp = 0u - r3;
    uint32_t carry = (r3 == 0);
    return tmp + r3 + carry;
}
