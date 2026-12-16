/*
 * fn_08295044 — S705 CM4 image, flash 0x08295044, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_08301fc8
 *   ldr r3, [pc, #0xc]
 *   ldr r4, [r3]
 *   bl ext_08301748
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x04024b74  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301748(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301fc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295044(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08301fc8(a0, a1, a2, a3);
    uint32_t r3 = 0x04024b74u;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    (void)ext_08301748(r0, a1, a2, r3);
    return r4;
}
