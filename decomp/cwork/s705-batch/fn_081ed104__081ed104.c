/*
 * fn_081ed104 — S705 CM4 image, flash 0x081ed104, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #1
 *   bl ext_08302348
 *   cbz r4, .L81ed120_081ed104
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08301c48
 * .L81ed120_081ed104:
 *   pop {r4, pc}
 *   .word 0x060215fc  @ pool +0x20
 *   .word 0x08331184  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed104(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r3 = a0;
    uint32_t r1 = 0x060215fcu;
    uint32_t r0 = 0x08331184u;
    uint32_t r2 = 1;
    r0 = ext_08302348(r0, r1, r2, r3);
    if (r4 == 0) {
        return r0;
    }
    return ext_08301c48(r4, r1, r2, r3);
}
