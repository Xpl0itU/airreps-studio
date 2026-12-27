/*
 * app_fn_08270490 -- S865 stock function at 0x08270490.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render passes its frame
 * (holding a0, a1, a2) to the call and afterwards reads
 * the halfwords at frame offsets 1012/1014; the local
 * array below is the same construction and the halfwords
 * are read back out of it. Both exits return the constant
 * the render leaves in r0. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08270438(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08270490(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t fb = *(volatile uint8_t *)(uintptr_t)0x14208686u;
    if (fb != 0)
        return 0u;
    uint32_t buf[3] = { a0, a1, a2 };
    uint32_t v = ext_08270438((uint32_t)(uintptr_t)buf, a1, a2, fb);
    if (v != 0)
        return 0x0832C278u;
    volatile uint8_t *out = (volatile uint8_t *)(uintptr_t)0x14208671u;
    uint32_t w0 = *(uint16_t *)((uint8_t *)buf + 4);
    out[17] = (uint8_t)w0;
    uint32_t w1 = *(uint16_t *)((uint8_t *)buf + 6);
    out[16] = (uint8_t)(w0 >> 8);
    out[19] = (uint8_t)(w1 >> 8);
    out[20] = (uint8_t)w1;
    return 0x0832C278u;
}
