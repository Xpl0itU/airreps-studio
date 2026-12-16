/*
 * fn_0824c84c — S705 CM4 image, flash 0x0824c84c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r1, #1]
 *   ldr r0, [r0]
 *   subs r3, #2
 *   cmp r3, #1
 *   ite ls
 *   movls r3, #0
 *   movhi r3, #1
 *   strb r3, [r0, #4]
 *   bl ext_0824c50c
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824c50c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824c84c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;

    r3 = r3 - 2;
    if (r3 <= 1)
        r3 = 0;
    else
        r3 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4) = (uint8_t)r3;
    (void)ext_0824c50c(r0, a1, a2, r3);
    return 0;
}
