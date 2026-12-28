/*
 * app_fn_081FDBC8 -- S865 stock function at 0x081fdbc8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 992
 * holds the second argument and frame + 1000 is passed
 * to callees on both working paths. Every path returns
 * 0, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4a64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082524b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271488(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fdbc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 992) = a1;
    uint32_t logres = ext_08309260(0x08338C50u, 0x0605DD85u, 0x00000002u, a0);
    uint32_t low = a1 & 0xFFu;
    uint32_t f1000 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    if (a0 == 0) {
        uint32_t v = ext_08221b84(logres, 0x0605DD85u, 0x00000002u, a0);
        if (v == low) {
            uint32_t x = ext_0821e998(v, 0x0605DD85u, 0x00000002u, a0);
            ext_08271488(x, 0x0605DD85u, 0x00000002u, a0);
            return 0;
        }
        *(volatile uint32_t *)(_frame + 1000) = 0u;
        *(volatile uint16_t *)(_frame + 1004) = (uint16_t)0u;
        uint32_t u = ext_08221a30(v, 0x0605DD85u, 0x00000002u, a0);
        uint32_t w = ext_08221b50(low, 0x0605DD85u, 0x00000002u, a0);
        uint32_t x = ext_0821e998(w, 0x0605DD85u, 0x00000002u, a0);
        ext_0820c1e6(f1000, x, 0x00000006u, a0);
        uint32_t y = ext_082219dc(u, x, 0x00000006u, a0);
        ext_08221a10(f1000, x, 0x00000006u, a0);
        uint32_t z = ext_0821e998(y, x, 0x00000006u, a0);
        ext_08271488(z, x, 0x00000006u, a0);
        return 0;
    }
    if (a0 == 1) {
        *(volatile uint8_t *)(_frame + 1000) = (uint8_t)0u;
        *(volatile uint8_t *)(_frame + 1001) = (uint8_t)low;
        ext_081f4a64(0u, 0x0605DD85u, 0x00000002u, a0);
        ext_082524b0(0xF8410003u, f1000, 0x00000002u, a0);
        ext_081ff7fc(0xF8410003u, f1000, 0x00000002u, a0);
        return 0;
    }
    return 0;
}
