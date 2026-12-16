/*
 * fn_08251b0c — S705 CM4 image, flash 0x08251b0c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r3, lr}
 * ldr r0, [pc, #0x10]
 * bl ext_0823dd18
 * pop.w {r3, lr}
 * ldr r0, [pc, #8]
 * b.w ext_08246054
 * .word 0x082516ed  @ pool +0x14
 * .word 0x0825150d  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823dd18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08246054(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08251b0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0823dd18(0x082516ed, a1, a2, a3);
    return ext_08246054(0x0825150d, a1, a2, a3);
}
