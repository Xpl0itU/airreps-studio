/*
 * fn_081f6e84 — S705 CM4 image, flash 0x081f6e84, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081f6bcc
 *   cbz r0, .L81f6ea0_081f6e84
 *   ldr r0, [r0, #4]
 *   cbz r0, .L81f6e96_081f6e84
 *   bl ext_081ed104
 *   .L81f6e96_081f6e84:
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081f6b78
 *   .L81f6ea0_081f6e84:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6bcc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6e84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f6bcc(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r0 != 0) {
        (void)ext_081ed104(r0, a1, a2, a3);
    }
    return ext_081f6b78(r4, a1, a2, a3);
}
