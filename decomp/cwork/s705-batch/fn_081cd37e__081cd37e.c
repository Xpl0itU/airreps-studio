/*
 * fn_081cd37e — S705 CM4 image, flash 0x081cd37e, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L81cd398_081cd37e
 *   cmp r0, #3
 *   beq .L81cd392_081cd37e
 *   cmp r0, #1
 *   beq .L81cd396_081cd37e
 *   cmp r0, #7
 *   ite eq
 *   moveq r0, #3
 *   movne r0, #0xff
 *   bx lr
 * .L81cd392_081cd37e:
 *   movs r0, #1
 *   bx lr
 * .L81cd396_081cd37e:
 *   movs r0, #2
 * .L81cd398_081cd37e:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cd37e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 == 0u) {
        return a0;
    }
    if (a0 == 3u) {
        return 1u;
    }
    if (a0 == 1u) {
        return 2u;
    }
    if (a0 == 7u) {
        return 3u;
    }
    return 0xffu;
}
