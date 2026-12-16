/*
 * fn_081ed050 — S705 CM4 image, flash 0x081ed050, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #7
 *   bl ext_0823c744
 *   uxtb r0, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823c744(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed050(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0823c744(7, a1, a2, a3);
    return r0 & 0xffu;
}
