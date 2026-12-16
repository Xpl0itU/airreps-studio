/*
 * fn_0833ce64 — S705 CM4 image, flash 0x0833ce64, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r0, #1
 *   bl ext_0835e220
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e220(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833ce64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0835e220(1, a0, a2, a3);
    return 0;
}
