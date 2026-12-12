/*
 * Candidate C reimplementation of the startup scatter-copy helper at
 * flash 0x081CA180 (app+0x180) in the S865 CM4 image.
 *
 * Original (16 bytes):
 *   cmp   r2, r3
 *   ittt  lo
 *   ldrlo r0, [r1], #4
 *   strlo r0, [r2], #4
 *   blo   .-8
 *   bx    lr
 * i.e. copy words from r1 (src) to r2 (dst) until r2 reaches r3 (end).
 * The register assignment (args in r1/r2/r3, scratch r0) is NOT the AAPCS
 * order — this is a private startup helper, so the C below pins its locals
 * to the same registers with GCC register variables to give the compiler
 * the best chance of reproducing the original code generation.
 */
#include <stdint.h>

void scatter_copy(void)
{
    register const uint32_t *src __asm__("r1");
    register uint32_t *dst __asm__("r2");
    register const uint32_t *end __asm__("r3");

    while (dst < end) {
        *dst++ = *src++;
    }
}
