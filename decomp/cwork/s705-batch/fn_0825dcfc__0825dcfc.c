/*
 * fn_0825dcfc — S705 CM4 image, flash 0x0825dcfc, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08301728
 *   ldr r1, [pc, #0x10]
 *   pop.w {r3, lr}
 *   movs r2, #0xa2
 *   add.w r0, r1, #0x3e
 *   b.w ext_08264098
 *   .word 0x060bd48a  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825dcfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08301728(a0, a1, a2, a3);
    uint32_t r1 = 0x060bd48a;
    uint32_t r0 = r1 + 0x3e;
    return ext_08264098(r0, r1, 0xa2, a3);
}
