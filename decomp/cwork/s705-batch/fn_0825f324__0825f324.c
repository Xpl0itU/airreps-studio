/*
 * fn_0825f324 — S705 CM4 image, flash 0x0825F324, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L825f330_0825f324
 *   bl ext_0823ba34
 *   movs r0, #0
 *   .L825f32e_0825f324:
 *   pop {r3, pc}
 *   .L825f330_0825f324:
 *   ldr r0, [pc, #0]
 *   b .L825f32e_0825f324
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823ba34(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825f324(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 == 0) {
        goto L825f330_0825f324;
    }
    (void)ext_0823ba34(a0, a1, a2, a3);
    r0 = 0;
L825f32e_0825f324:
    return r0;
L825f330_0825f324:
    r0 = 0x03fffff1u;
    goto L825f32e_0825f324;
}
