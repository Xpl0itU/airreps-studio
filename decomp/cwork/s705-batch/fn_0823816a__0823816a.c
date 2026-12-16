/*
 * fn_0823816a — S705 CM4 image, flash 0x0823816a, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8238176_0823816a
 *   str r3, [r1]
 *   movs r0, #0
 *   str r3, [r2]
 *   bx lr
 * .L8238176_0823816a:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823816a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
    if (r3 == 0u)
        return 0xfffffffdu;
    *(uint32_t *)(uintptr_t)a1 = r3;
    *(uint32_t *)(uintptr_t)a2 = r3;
    return 0u;
}
