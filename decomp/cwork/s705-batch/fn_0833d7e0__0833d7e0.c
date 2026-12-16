/*
 * fn_0833d7e0 — S705 CM4 image, flash 0x0833d7e0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 * .L833d7e4_0833d7e0:
 *   mov r0, r4
 *   bl ext_0833af10
 *   movs r0, #9
 *   bl ext_0833b584
 *   cbz r0, .L833d7fa_0833d7e0
 *   ldr r0, [r4]
 *   bl ext_0833af54
 *   b .L833d7e4_0833d7e0
 * .L833d7fa_0833d7e0:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833af10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833af54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833b584(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833d7e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0;
L833d7e4_0833d7e0:
    (void)ext_0833af10(r4, a1, a2, a3);
    r0 = ext_0833b584(9, a1, a2, a3);
    if (r0 == 0)
        goto L833d7fa_0833d7e0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4);
    (void)ext_0833af54(r0, a1, a2, a3);
    goto L833d7e4_0833d7e0;
L833d7fa_0833d7e0:
    return r0;
}
