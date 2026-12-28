/*
 * app_fn_0828B230 -- S865 stock function at 0x0828b230.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record built at
 * frame + 980 is passed to three callees, so the render's
 * zeroing prelude stays; the dead saves are dropped. The
 * last call's second argument is 0x0828ACF5 on both arms
 * of the IT select, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08284044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828b230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 980);
    ext_082665c0(rec, 0u, 0x1Cu, a3);
    uint32_t t = ext_08285ea8(a0, 0u, 0x1Cu, a3);
    *(volatile uint32_t *)(_frame + 996) = 0x0832D9D8u;
    *(volatile uint16_t *)(_frame + 992) = 0xAu;
    *(volatile uint32_t *)(_frame + 1000) = a1;
    *(volatile uint32_t *)(_frame + 1004) = a0;
    ext_08283798(rec, t, 6u, 0xAu);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 28);
    uint32_t sel = (b != 0) ? 0x0828ACF5u : 0x08289DD1u;
    *(volatile uint32_t *)(_frame + 988) = sel;
    return ext_08284044(rec, b, 0x0828ACF5u, sel);
}
