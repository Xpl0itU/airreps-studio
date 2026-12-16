/*
 * fn_08238398 — S705 CM4 image, flash 0x08238398, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_082e4e28
 *   str r0, [r4]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e4e28(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238398(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_082e4e28(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r0;
    return 0u;
}
