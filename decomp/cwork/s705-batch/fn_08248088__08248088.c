/*
 * fn_08248088 — S705 CM4 image, flash 0x08248088, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082493e0
 *   bl ext_0824952c
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082493e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824952c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08248088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082493e0(a0, a1, a2, a3);
    (void)ext_0824952c(r0, a1, a2, a3);
    return 0;
}
