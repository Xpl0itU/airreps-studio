/*
 * fn_0827f588 — S705 CM4 image, flash 0x0827f588, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0827efc4
 *   bl ext_08291704
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827efc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291704(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f588(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0827efc4(a0, a1, a2, a3);
    return ext_08291704(r0, a1, a2, a3);
}
