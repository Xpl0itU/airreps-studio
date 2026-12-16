/*
 * fn_081ddcce — S705 CM4 image, flash 0x081ddcce, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #1
 *   movs r0, #0
 *   bl ext_081de2ec
 *   bl ext_081decd8
 *   movs r1, #0
 *   mov r0, r1
 *   bl ext_081de2ec
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de2ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081decd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ddcce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081de2ec(0, 1, a2, a3);
    r0 = ext_081decd8(r0, 1, a2, a3);
    (void)ext_081de2ec(0, 0, a2, a3);
    return 0;
}
