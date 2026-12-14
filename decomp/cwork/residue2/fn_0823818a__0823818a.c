/*
 * fn_0823818a — S865 CM4 image, flash 0x0823818a, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   cbz r3, .L8238196_0823818a
 *   str r3, [r1]
 *   movs r0, #0
 *   str r3, [r2]
 *   bx lr
 * .L8238196_0823818a:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823818a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0);

    if (r3 == 0) {
        goto L8238196_0823818a;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r3;
    return 0;

L8238196_0823818a:
    return ~2u; /* mvn.w r0, #2 */
}
