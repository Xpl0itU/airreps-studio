/*
 * fn_081da904 — S605 CM4 image, flash 0x081DA904, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81da90e_081da904
 *   cbz r1, .L81da90e_081da904
 *   cbz r2, .L81da90e_081da904
 *   cbnz r3, .L81da91e_081da904
 * .L81da90e_081da904:
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08305668
 *   mvn.w r0, #1
 * .L81da91c_081da904:
 *   pop {r3, pc}
 * .L81da91e_081da904:
 *   movs r0, #0
 *   b .L81da91c_081da904
 *   .word 0x08335240
 *   .word 0x0600e5e6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305668(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081da904(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0 || a2 == 0 || a3 == 0) {
        (void)ext_08305668(0x08335240u, 0x0600e5e6u, 0u, a3);
        return 0xfffffffeu;
    }
    return 0;
}
