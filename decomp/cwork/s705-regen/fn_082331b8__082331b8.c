/*
 * fn_082331b8 — S705 CM4 image, flash 0x082331B8, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [sp]
 *   movs r2, #0
 *   str r2, [r3]
 *   str r2, [r1]
 *   str r2, [r3, #4]
 *   str r2, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082331b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint32_t *)(uintptr_t)&a0; /* ponytail: ldr r1,[sp] — SP is unmodelled by the fixed 4-arg C signature; stand-in reads the caller-side stack word via the first parameter's spill slot; upgrade: harness supplies a stack base and this becomes a 5th (stack) argument load */
    uint32_t r2 = 0;
    *(uint32_t *)(uintptr_t)a3 = r2;
    *(uint32_t *)(uintptr_t)r1 = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 4) = r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 4) = r2;
    return a0;
}
