/*
 * app_fn_0827B2CC -- S865 stock function at 0x0827b2cc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 1000 is passed to
 * ext_0827aa78. A null handle logs through ext_081fc7fc
 * (id 0x78B); a +0 halfword above 2 logs again (id
 * 0x78C). It builds the descriptor (1 at +1000, the a2
 * byte at +1001, tag 2 for a zero halfword else 6 at
 * +1002, the handle at +1004) and returns the
 * ext_0827aa78 result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827b2cc(uint32_t arg0, uint32_t rec, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = rec;

    if (arg0 == 0)
        ext_081fc7fc(arg0, 0x060DAB65u + 0x4Au, 0x060DAB65u, 0x78Bu);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)rec;
    if (hw > 2u)
        ext_081fc7fc(0, 0x060DABC9u + 0x4Au, 0x060DABC9u, 0x78Cu);
    *(uint8_t *)(_frame + 1000) = 1;
    *(uint8_t *)(_frame + 1001) = (uint8_t)arg2;
    uint32_t tag = (hw == 0) ? 2u : 6u;
    *(uint16_t *)(_frame + 1002) = (uint16_t)tag;
    *(uint32_t *)(_frame + 1004) = rec;
    return ext_0827aa78(arg0, (uint32_t)(uintptr_t)(_frame + 1000), 0, tag);
}
