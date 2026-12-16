/*
 * fn_08351584 — S705 CM4 image, flash 0x08351584, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0835155a
 *   ldr.w r3, [r4, #0x130]
 *   ldrh r2, [r3]
 *   movs r3, #1
 *   lsl.w r0, r3, r0
 *   tst r2, r0
 *   ite ne
 *   movne r0, r3
 *   moveq r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835155a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08351584(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_0835155a(a0, a1, a2, a3);
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x130);
    a2 = *(uint16_t *)(uintptr_t)a3;
    a3 = 1;
    a0 = a3 << (a0 & 0xff);
    if ((a2 & a0) != 0) {
        a0 = a3;
    } else {
        a0 = 0;
    }
    return a0;
}
