/*
 * fn_0821ef76 — S705 CM4 image, flash 0x0821ef76, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   bl ext_0821ec28
 *   b ext_0821ef3c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ef3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821ef76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0821ec28(a0, a1, a2, a3);
    return ext_0821ef3c(r0, a1, a2, a3);
}
