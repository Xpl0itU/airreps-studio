/*
 * fn_0834b3ee — S705 CM4 image, flash 0x0834b3ee, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0835e860
 *   ldr r0, [r0, #0xc]
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e860(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834b3ee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0835e860(a0, a1, a2, a3);
    return *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
}
