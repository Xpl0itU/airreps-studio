/*
 * fn_083512e6 — S705 CM4 image, flash 0x083512e6, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08351252
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08351296
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08351252(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351296(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083512e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_08351252(a0, a1, a2, a3);
    a0 = r4;
    return ext_08351296(a0, a1, a2, a3);
}
