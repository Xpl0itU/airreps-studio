/*
 * fn_0826560e — S705 CM4 image, flash 0x0826560e, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081e5098
 *   pop.w {r3, lr}
 *   b.w ext_081e4f50
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4f50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826560e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081e5098(a0, a1, a2, a3);
    return ext_081e4f50(r0, a1, a2, a3);
}
