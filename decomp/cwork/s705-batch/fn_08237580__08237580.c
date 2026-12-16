/*
 * fn_08237580 — S705 CM4 image, flash 0x08237580, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081d9b0c
 *   bl ext_081d99d0
 *   str r0, [r4]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d99d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b0c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08237580(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081d9b0c(a0, a1, a2, a3);
    r0 = ext_081d99d0(r0, a1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4) = r0;
    return 0;
}
