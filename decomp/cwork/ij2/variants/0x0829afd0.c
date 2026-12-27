/*
 * app_fn_0829AFD0 -- S865 stock function at 0x0829afd0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is retained: a context word at
 * _frame + 984 is stored before each ext_0829aa14
 * call and the result byte is kept at _frame + 999.
 * The repeated call pattern is factored into a
 * helper with identical effects.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829aa14(uint32_t, uint32_t, uint32_t, uint32_t);
static uint32_t probe(volatile uint8_t *f, uint32_t code, uint32_t field,
                      uint32_t str, uint32_t tbl, uint32_t ctx)
{
    *(volatile uint32_t *)(f + 984) = ctx;
    uint32_t r = ext_0829aa14(code, field, str, tbl);
    *(volatile uint8_t *)(f + 999) = (uint8_t)r;
    return r;
}
uint32_t fn_0829afd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t r = probe(_frame, 1u,
                       *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2)
                           & 0xFFu,
                       0x14208925u, 0x14241D8Cu, 0x14241D50u);
    uint8_t res = (uint8_t)r;
    *(volatile uint8_t *)(uintptr_t)0x14208924u = (uint8_t)(res - 1u);
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14241D8Cu;
    uint32_t val = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)tbl + ((res + 0x7FFFFFFFu) << 1));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)(
        *(volatile uint32_t *)(uintptr_t)0x14208948u) + 20) = (uint16_t)val;
    if (*(volatile uint8_t *)(uintptr_t)0x142423E8u == 0) {
        r = probe(_frame, 0x0Bu,
                  *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 22)
                      & 0xFFu,
                  0x14208937u, 0x14241DA8u, 0x14241D6Cu);
        res = (uint8_t)r;
        *(volatile uint8_t *)(uintptr_t)0x14208936u = (uint8_t)(res - 1u);
        tbl = *(volatile uint32_t *)(uintptr_t)0x14241DA8u;
        val = *(volatile uint16_t *)(
            (uint8_t *)(uintptr_t)tbl + ((res + 0x7FFFFFFFu) << 1));
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)(
            *(volatile uint32_t *)(uintptr_t)0x14208938u) + 20)
            = (uint16_t)val;
        r = probe(_frame, 0x0Cu,
                  *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 24)
                      & 0xFFu,
                  0x14208935u, 0x14241DA4u, 0x14241D68u);
        res = (uint8_t)r;
        *(volatile uint8_t *)(uintptr_t)0x14208934u = (uint8_t)(res - 1u);
    }
    r = probe(_frame, 2u,
              *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) & 0xFFu,
              0x1420892Fu, 0x14241D98u, 0x14241D5Cu);
    res = (uint8_t)r;
    *(volatile uint8_t *)(uintptr_t)0x1420892Eu = (uint8_t)(res - 1u);
    tbl = *(volatile uint32_t *)(uintptr_t)0x14241D98u;
    val = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)tbl + ((res + 0x7FFFFFFFu) << 1));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)(
        *(volatile uint32_t *)(uintptr_t)0x14208938u) + 20) = (uint16_t)val;
    r = probe(_frame, 3u,
              *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 6) & 0xFFu,
              0x1420892Bu, 0x14241D90u, 0x14241D54u);
    res = (uint8_t)r;
    *(volatile uint8_t *)(uintptr_t)0x1420892Au = (uint8_t)(res - 1u);
    r = probe(_frame, 0u,
              *(volatile uint16_t *)(uintptr_t)a0 & 0xFFu,
              0x1420891Fu, 0x14241D78u, 0x14241D3Cu);
    res = (uint8_t)r;
    *(volatile uint8_t *)(uintptr_t)0x1420891Eu = (uint8_t)(res - 1u);
    uint32_t base2 = *(volatile uint32_t *)(uintptr_t)0x14241D3Cu;
    tbl = *(volatile uint32_t *)(uintptr_t)0x14241D78u;
    val = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)tbl + ((res + 0x7FFFFFFFu) << 1));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)(
        *(volatile uint32_t *)(uintptr_t)0x14208944u) + 20) = (uint16_t)val;
    uint32_t lo = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)base2 + ((res + 0x7FFFFFFFu) << 1));
    uint32_t hi = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)base2 + ((res + 0x7FFFFFFFu) << 1));
    *(volatile uint32_t *)(uintptr_t)0xB1000034u = (lo & 0xFFFFu) | (hi << 16);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0xB1000034u - 48u);
    *(volatile uint32_t *)(uintptr_t)(0xB1000034u - 48u) = w | 1u;
    return r;
}
