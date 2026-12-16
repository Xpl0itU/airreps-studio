/*
 * fn_0829c8ec — S705 CM4 image, flash 0x0829c8ec, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r0, r2
 *   bl ext_081fd324
 *   mov r0, r4
 *   bl ext_08301ba8
 *   movs r0, #0
 *   pop {r4, pc}
 *   .word 0x0605a298  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829c8ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0605a298u;
    uint32_t r4 = a0;
    (void)ext_081fd324(0, r1, 0, a3);
    (void)ext_08301ba8(r4, r1, 0, a3);
    return 0;
}
