/*
 * fn_08283310 — S865 CM4 image, flash 0x08283310, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08282d4c
 *   bl ext_0829548c
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829548c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283310(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08282d4c(a0, a1, a2, a3);

    return ext_0829548c(r0, a1, a2, a3);
}
