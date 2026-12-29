/*
 * app_fn_0823BA54 -- S865 stock function at 0x0823ba54.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the context at
 * frame + 920 is passed to every callee, so the render's
 * zeroing prelude stays; the dead saves are dropped. The
 * four state words are built by the render's stepwise
 * arithmetic, transcribed as written. The final call's
 * second argument is a0 when the middle call succeeded
 * and a2 when the fallback ran, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823b1b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823b1bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823b92c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823b9a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ba54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t ctx = (uint32_t)(uintptr_t)(_frame + 920);
    ext_0823b1b4(ctx, a1, a2, a3);
    *(volatile uint32_t *)(_frame + 920) = 0u;
    *(volatile uint32_t *)(_frame + 924) = 0u;
    uint32_t v = 0x67452301u;
    *(volatile uint32_t *)(_frame + 928) = v;
    v = v + 0x88888888u;
    *(volatile uint32_t *)(_frame + 932) = v;
    v = v + 0xA9000000u;
    v = v - 0x0012C000u;
    v = v - 0x00000E8Bu;
    *(volatile uint32_t *)(_frame + 936) = v;
    v = v - 0x88888888u;
    *(volatile uint32_t *)(_frame + 940) = v;
    uint32_t t = ext_0823b92c(ctx, a0, a1, v);
    uint32_t last = a0;
    if (t == 0) {
        t = ext_0823b9a6(ctx, a2, a1, v);
        last = a2;
    }
    ext_0823b1bc(ctx, last, a1, v);
    return t;
}
