/*
 * fn_082abd52 — S865 CM4 image, flash 0x082abd52, 16 bytes.
 * Module: bt/dm2l/hci_cmd_evt [bt/dm2l/hci_cmd_evt]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r2
 *   movs r4, #0xc
 *   strh.w r4, [r3], #0xc
 *   strb r1, [r2, #0xc]
 *   strb r0, [r3, #1]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082abd52(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a2;
    uint32_t r4 = 0xc;

    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r4; /* strh.w r4, [r3], #0xc */
    r3 = r3 + 0xc;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 0xc) = (uint8_t)a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a0;
    return a0;
}
