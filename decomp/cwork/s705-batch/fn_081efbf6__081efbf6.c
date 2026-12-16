/*
 * fn_081efbf6 — S705 CM4 image, flash 0x081efbf6, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   bl ext_081ed798
 *   cbz r0, .L81efc04_081efbf6
 *   bl ext_081eaaf8
 * .L81efc04_081efbf6:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081eaaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed798(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081efbf6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a2;
    r0 = ext_081ed798(r0, a1, a2, a3);
    if (r0 != 0) {
        (void)ext_081eaaf8(r0, a1, a2, a3);
    }
    return 0;
}
