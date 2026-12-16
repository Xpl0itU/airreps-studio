/*
 * fn_08294368 — S705 CM4 image, flash 0x08294368, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r0, [r0, #0x16]
 *   b.w ext_082e266a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e266a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294368(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x16);
    return ext_082e266a(r0, a1, a2, a3);
}
