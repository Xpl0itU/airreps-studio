/*
 * fn_08252fe4 — S705 CM4 image, flash 0x08252fe4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r4, lr}
 * movs r1, #0
 * mov r4, r0
 * bl ext_08252cd4
 * mov r0, r4
 * pop.w {r4, lr}
 * b.w ext_08301c48
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08252cd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08252fe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_08252cd4(a0, 0, a2, a3);
    r4 = a0;
    return ext_08301c48(r4, 0, a2, a3);
}
