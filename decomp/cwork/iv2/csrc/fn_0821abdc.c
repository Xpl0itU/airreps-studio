/*
 * app_fn_0821ABDC -- S865 stock function at 0x0821abdc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's shift pair is
 * the bit test ((0xA0B >> b) & 1), and the shifted word
 * itself flows into the last two calls as their fourth
 * argument, as rendered. The error return is 0x03FFFFF1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a27a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821af54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082221a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821abdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_082221a8(a0, a1, a2, a3);
    uint32_t v = ext_0821a1f0(u, a1, a2, a3);
    if (u == 0)
        return 0x03FFFFF1u;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 8);
    if (b > 0xBu)
        return 0x03FFFFF1u;
    uint32_t shifted = (0x0A0Bu >> b) << 0x1Fu;
    if ((int32_t)shifted >= 0)
        return 0x03FFFFF1u;
    uint32_t w = ext_0821a27a(v, u, b, shifted);
    if (w == 0)
        return 0x03FFFFF1u;
    ext_0821af54(v, w, a0, shifted);
    return 0;
}
