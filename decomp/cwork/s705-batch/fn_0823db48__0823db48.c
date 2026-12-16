/*
 * fn_0823db48 — S705 CM4 image, flash 0x0823db48, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081d0f1e
 *   cbz r0, .L823db5e_0823db48
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   b.w ext_08302348
 * .L823db5e_0823db48:
 *   pop {r3, pc}
 *   .word 0x0609ed83  @ pool +0x18
 *   .word 0x08331034  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f1e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823db48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d0f1e(a0, a1, a2, a3);
    if (r0 != 0) {
        uint32_t r1 = 0x0609ed83u;
        r0 = 0x08331034u;
        uint32_t r2 = 0;
        return ext_08302348(r0, r1, r2, a3);
    }
    return r0;
}
