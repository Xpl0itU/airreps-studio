/*
 * fn_0825b634 — S705 CM4 image, flash 0x0825b634, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L825b63c_0825b634
 *   ldr r3, [pc, #0x10]
 *   str r0, [r3]
 *   bx lr
 * .L825b63c_0825b634:
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0x3d
 *   add.w r0, r1, #0x6b
 *   b.w ext_08264098
 *   .word 0x1423aecc  @ pool +0x14
 *   .word 0x060ba172  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b634(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return ext_08264098(0x060ba1dd, 0x060ba172, 0x3d, a3);
    }
    *(uint32_t *)(uintptr_t)0x1423aecc = a0;
    return a0;
}
