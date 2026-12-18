/*
 * fn_0821f8ca — S605 CM4 image, flash 0x0821F8CA, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldr.w r3, [r5, #0xb8]
 * str r3, [r4]
 * b ext_0821f86c
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_0821f86c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821f8ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0xb8);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4) = a3;
    return ext_0821f86c(a0, a1, a2, a3);
}
