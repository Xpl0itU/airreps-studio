/*
 * fn_081d756a — S705 CM4 image, flash 0x081d756a, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081d9b04
 *   bl ext_081d9a04
 *   str r0, [r4]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9a04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9b04(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d756a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081d9b04(a0, a1, a2, a3);
    r0 = ext_081d9a04(r0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r0;
    return 0;
}
