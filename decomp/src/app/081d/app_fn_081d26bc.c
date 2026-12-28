/*
 * app_fn_081D26BC -- S865 stock function at 0x081d26bc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The frame is retained: the record at frame + 968 is
 * built and read back, the halfword at frame + 991 is
 * loaded on both long paths, and frame addresses are
 * passed to two callees. The three entry modes share the
 * final log callee; the render's division-by-constant
 * zero guards are vacuous (the divisor is the constant
 * 0x3E8) and the divisions are written plainly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d26bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 0) {
        ext_08309260(0x08339318u, 0x06005B3Au, 0u, a3);
        uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14209AECu;
        if (g == 0) {
            ext_081d1588(0x00000108u, 0x0000001Fu, 0x00000008u, 0u);
            uint32_t w = ext_081d11ec(0x00000108u, 0x0000FFFFu, 0u, 0u);
            return ext_08309260(0x08339318u, 0x06005B7Du, 0x00000001u, w);
        }
        uint32_t d = ext_081d4da8(0x00000122u,
                     (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u,
                     0x0000000Du, a3);
        if (d != 1)
            return d;
        *(volatile uint32_t *)(_frame + 980) = 0u;
        ext_08309e40((uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu,
                     (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u,
                     0x0000000Du, a3);
        uint32_t m = ext_081d11ec(0x0000010Au, 0x000000FFu, 0x00000008u, a3);
        uint32_t hw = *(volatile uint16_t *)(_frame + 991);
        uint32_t prod = 0x000009C4u * m + 0x0006D800u + 0x000005D0u;
        uint32_t res = ext_081d4bc8(hw * g, prod, 0x00000008u, 0x000009C4u);
        uint32_t cap = (res >= 0x0000001Fu) ? 0x0000001Fu : res;
        ext_081d1588(0x00000108u, 0x0000001Fu, 0x00000008u, cap);
        ext_08308c40(*(volatile uint32_t *)(_frame + 980),
                     0x0000001Fu, 0x00000008u, cap);
        *(volatile uint32_t *)(_frame + 968) = prod / 0x000003E8u;
        ext_08309260(0x08339318u, 0x06005BD1u, 0x00000002u, g);
        ext_08309260(0x08339318u, 0x06005C2Eu, d, hw);
        ext_08309260(0x08339318u, 0x06005C72u, d, cap);
        uint32_t z = ext_081d11ec(0x00000108u, 0x0000001Fu, 0x00000008u, cap);
        return ext_08309260(0x08339318u, 0x06005CB9u, d, z);
    }
    if (a0 == 3) {
        ext_08309260(0x08339318u, 0x06005D02u, 0u, a3);
        uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14209AE8u;
        if (g == 0) {
            ext_081d1588(0x00000194u, 0x0000003Fu, 0x00000008u, 0u);
            uint32_t w = ext_081d11ec(0x00000194u, 0x0000FFFFu, 0u, 0u);
            return ext_08309260(0x08339318u, 0x06005D46u, 0x00000001u, w);
        }
        uint32_t t = *(volatile uint32_t *)(uintptr_t)0x14209AE4u;
        uint32_t m = ext_081d11ec(0x00000196u, 0x0000007Fu,
                                  (t == 1) ? 0u : 0x00000008u, t);
        uint32_t d = ext_081d4da8(0x00000193u,
                     (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u,
                     0x0000000Du, t);
        if (d != 1)
            return d;
        uint32_t hw = *(volatile uint16_t *)(_frame + 991);
        uint32_t prod = 0x00002710u * m + 0x0009E000u + 0x00000B10u;
        uint32_t res = ext_081d4bc8(hw * g, prod, 0x0000000Du, 0x00002710u);
        uint32_t cap = (res >= 0x0000001Fu) ? 0x0000001Fu : res;
        ext_081d1588(0x00000194u, 0x0000003Fu, 0x00000008u, cap);
        *(volatile uint32_t *)(_frame + 968) = prod / 0x000003E8u;
        ext_08309260(0x08339318u, 0x06005D9Au, 0x00000002u, g);
        ext_08309260(0x08339318u, 0x06005DF8u, d, hw);
        ext_08309260(0x08339318u, 0x06005E3Du, d, cap);
        uint32_t z = ext_081d11ec(0x00000194u, 0x0000003Fu, 0x00000008u, cap);
        return ext_08309260(0x08339318u, 0x06005E84u, d, z);
    }
    return a0;
}
