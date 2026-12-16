/*
 * fn_082cd848 — S705 CM4 image, flash 0x082cd848, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   bl ext_08301aa8
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 *   .word 0x14244674  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301aa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cd848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14244674u;
    uint32_t v = ext_08301aa8(r0, a1, a2, a3);
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
