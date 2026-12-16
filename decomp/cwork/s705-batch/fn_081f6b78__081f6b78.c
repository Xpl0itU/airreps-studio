/*
 * fn_081f6b78 — S705 CM4 image, flash 0x081f6b78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cbz r0, .L81f6b92_081f6b78
 *   bl ext_081f6d24
 *   mov r4, r0
 *   cbz r0, .L81f6b90_081f6b78
 *   bl ext_081f6d14
 *   mov r0, r4
 *   bl ext_081f6c86
 *   movs r0, #0
 *   .L81f6b90_081f6b78:
 *   pop {r4, pc}
 *   .L81f6b92_081f6b78:
 *   movs r0, #3
 *   b .L81f6b90_081f6b78
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f6c86(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6b78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 3;
    }
    uint32_t r4 = ext_081f6d24(a0, a1, a2, a3);
    if (r4 == 0) {
        return 0;
    }
    (void)ext_081f6d14(r4, a1, a2, a3);
    (void)ext_081f6c86(r4, a1, a2, a3);
    return 0;
}
