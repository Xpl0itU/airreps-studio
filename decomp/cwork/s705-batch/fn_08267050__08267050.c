/*
 * fn_08267050 — S705 CM4 image, flash 0x08267050, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #1
 *   bl ext_08300f68
 *   cmp r0, #0
 *   ble .L8267064_08267050
 *   pop.w {r3, lr}
 *   b.w ext_081e5100
 * .L8267064_08267050:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08300f68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08267050(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 1;
    r0 = ext_08300f68(r0, a1, a2, a3);
    if ((int32_t)r0 <= 0) {
        return r0;
    }
    return ext_081e5100(r0, a1, a2, a3);
}
