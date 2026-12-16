/*
 * fn_0823ec44 — S705 CM4 image, flash 0x0823ec44, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   movs r0, #5
 *   bl ext_0823c744
 *   mov r4, r0
 *   mov r1, r0
 *   ldr r0, [pc, #0x10]
 *   bl ext_081e4794
 *   cmp r4, r5
 *   ite ls
 *   movls r0, #0
 *   movhi r0, #1
 *   pop {r3, r4, r5, pc}
 *   .word 0x0609f9de  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4794(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c744(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823ec44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r4;
    uint32_t r0 = 5;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r0 = ext_0823c744(r0, r1, r2, r3);
    r4 = r0;
    r1 = r0;
    r0 = 0x0609f9deu;
    r0 = ext_081e4794(r0, r1, r2, r3);
    return (r4 <= r5) ? 0 : 1;
}
