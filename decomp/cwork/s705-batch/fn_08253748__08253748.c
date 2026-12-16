/*
 * fn_08253748 — S705 CM4 image, flash 0x08253748, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * push {r3, lr}
 * bl ext_08253d24
 * cbz r0, .L8253758_08253748
 * ldrh r3, [r0, #4]
 * cbz r3, .L8253758_08253748
 * ldr r0, [r0]
 * .L8253756_08253748:
 * pop {r3, pc}
 * .L8253758_08253748:
 * mov.w r0, #-1
 * b .L8253756_08253748
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08253748(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08253d24(a0, a1, a2, a3);
    if (r0 == 0)
        return 0xffffffffu;
    uint16_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r3 == 0)
        return 0xffffffffu;
    return *(uint32_t *)(uintptr_t)r0;
}
