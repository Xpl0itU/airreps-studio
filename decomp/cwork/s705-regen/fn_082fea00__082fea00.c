/*
 * fn_082fea00 — S705 CM4 image, flash 0x082FEA00, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * mov r3, r2
 * mov r2, r1
 * mov r1, r0
 * ldr r0, [pc, #8]
 * ldr r0, [r0]
 * b.w ext_082fe908
 * .word 0x14209118
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082fe908(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fea00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14209118;
    (void)a3;
    return ext_082fe908(r0, r1, r2, r3);
}
