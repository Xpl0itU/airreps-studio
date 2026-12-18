/*
 * fn_0824a348 — S605 CM4 image, flash 0x0824A348, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [r6]
 *   movs r1, #0
 *   bl ext_08249dbc
 *   b ext_08249e5a
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_08249dbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249e5a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824a348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)r6 + 0);
    a1 = 0;
    ext_08249dbc(a0, a1, a2, a3);
    return ext_08249e5a(a0, a1, a2, a3);
}
