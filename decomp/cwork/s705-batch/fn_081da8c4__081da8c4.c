/*
 * fn_081da8c4 — S705 CM4 image, flash 0x081DA8C4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81da8ce_081da8c4
 *   cbz r1, .L81da8ce_081da8c4
 *   cbz r2, .L81da8ce_081da8c4
 *   cbnz r3, .L81da8de_081da8c4
 * .L81da8ce_081da8c4:
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08301288
 *   mvn.w r0, #1
 * .L81da8dc_081da8c4:
 *   pop {r3, pc}
 * .L81da8de_081da8c4:
 *   movs r0, #0
 *   b .L81da8dc_081da8c4
 *   .word 0x083310c0  @ pool +0x20
 *   .word 0x0600e582  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301288(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da8c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0 || a3 == 0) {
        (void)ext_08301288(0x083310c0, 0x0600e582, 0, a3);
        return 0xfffffffe;
    }
    return 0;
}
