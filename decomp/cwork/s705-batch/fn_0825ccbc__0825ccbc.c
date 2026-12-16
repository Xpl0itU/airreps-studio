/*
 * fn_0825ccbc — S705 CM4 image, flash 0x0825ccbc, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3]
 *   bl ext_0825cbd4
 *   pop.w {r3, lr}
 *   b.w ext_0825cc84
 *   .word 0x1423af12  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825cbd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825cc84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825ccbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)0x1423af12 = 0;
    uint32_t r0 = ext_0825cbd4(a0, a1, 0, 0x1423af12);
    return ext_0825cc84(r0, a1, 0, a3);
}
