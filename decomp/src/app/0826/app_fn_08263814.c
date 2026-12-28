/*
 * app_fn_08263814 -- S865 stock function at 0x08263814.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The frame is retained: the record at frame + 896 is
 * built by the three copy loops and the trailing stores,
 * and its addresses are passed to the final callee. The
 * copy loops run the render's exact trip counts (3, 1
 * and 2 eight-byte steps) with the post-loop cursor
 * stores transcribed.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08274ccc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08263814(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 904) =
        *(volatile uint32_t *)(uintptr_t)0x0832919Du;
    *(volatile uint16_t *)(_frame + 908) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x0832919Du + 4);
    uint32_t src = 0x0830B11Au;
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000050u;
    do {
        *(volatile uint32_t *)(uintptr_t)dst =
            *(volatile uint32_t *)(uintptr_t)src;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 4);
        dst += 8;
        src += 8;
    } while (src != 0x0830B11Au + 0x00000018u);
    *(volatile uint8_t *)(_frame + 920) = (uint8_t)0u;
    *(volatile uint8_t *)(_frame + 932) = (uint8_t)0u;
    src = 0x0830B132u;
    dst = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000028u;
    do {
        *(volatile uint32_t *)(uintptr_t)dst =
            *(volatile uint32_t *)(uintptr_t)src;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 4);
        dst += 8;
        src += 8;
    } while (src != 0x0830B132u + 0x00000008u);
    *(volatile uint32_t *)(uintptr_t)dst =
        *(volatile uint32_t *)(uintptr_t)src;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 4) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 4);
    src = 0x0830B141u;
    dst = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000038u;
    do {
        *(volatile uint32_t *)(uintptr_t)dst =
            *(volatile uint32_t *)(uintptr_t)src;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 4);
        dst += 8;
        src += 8;
    } while (src != 0x0830B141u + 0x00000010u);
    *(volatile uint32_t *)(uintptr_t)dst =
        *(volatile uint32_t *)(uintptr_t)src;
    uint32_t hi = a0 >> 4;
    uint32_t lo = a0 & 0x0000000Fu;
    hi += (a0 <= 0x0000009Fu) ? 0x00000030u : 0x00000037u;
    lo += (lo <= 9u) ? 0x00000030u : 0x00000037u;
    *(volatile uint8_t *)(_frame + 950) = (uint8_t)lo;
    *(volatile uint8_t *)(_frame + 972) = (uint8_t)lo;
    *(volatile uint16_t *)(_frame + 912) = (uint16_t)0x0000000Fu;
    *(volatile uint16_t *)(_frame + 924) = (uint16_t)0x00000015u;
    *(volatile uint8_t *)(_frame + 949) = (uint8_t)hi;
    *(volatile uint8_t *)(_frame + 971) = (uint8_t)hi;
    *(volatile uint32_t *)(_frame + 896) =
        (uint32_t)(uintptr_t)(_frame + 896) + 0x0000001Cu;
    *(volatile uint8_t *)(_frame + 998) = (uint8_t)a0;
    *(volatile uint32_t *)(_frame + 916) = 0x0830B132u;
    *(volatile uint32_t *)(_frame + 928) =
        (uint32_t)(uintptr_t)(_frame + 896) + 0x00000038u;
    *(volatile uint8_t *)(_frame + 909) = (uint8_t)a0;
    return ext_08274ccc(a0, (uint32_t)(uintptr_t)(_frame + 896) + 0x00000008u,
                        a2, (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u);
}
