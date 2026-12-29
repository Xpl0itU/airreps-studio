/*
 * app_fn_08294A64 -- S865 stock function at 0x08294a64.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record built at
 * _frame + 976 is passed to the final registration call.
 * On the bit-set path the byte at a0 + 13 is reloaded after
 * the clear-down call and the masked value is both stored
 * back and passed on, exactly as the render's r3 flows.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082943e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08294a64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t d = a0 - 0x1Cu;
    ext_081fc2e4(0x0830F7C8u, 0x0602A368u, 1u, d);
    if (d == 0)
        ext_081fc7fc(0u, 0x060E2AE5u + 0x4Eu, 0x060E2AE5u, 0x2DAu);
    uint32_t s = ext_08285ea8(d, 0x0602A368u, 1u, d);
    uint32_t b13 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 13);
    *(volatile uint32_t *)(_frame + 984) = 0u;
    *(volatile uint32_t *)(_frame + 988) = 0u;
    *(volatile uint32_t *)(_frame + 992) = 0u;
    *(volatile uint32_t *)(_frame + 996) = 0u;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 976) + 8u;
    uint32_t arg3 = b13;
    if ((b13 & 2u) != 0) {
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
        ext_08283798(rec, w8 + 3u, 0x10u, b13);
        uint32_t w8b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
        ext_082824b0(0u, w8b, 0x0832E1EFu, 0x2E1u);
        uint32_t b13b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 13);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = 0u;
        arg3 = b13b & ~2u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 13) =
            (uint8_t)arg3;
    } else {
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
        ext_08283798(rec, w8, 0x10u, b13);
    }
    *(volatile uint32_t *)(_frame + 976) = s;
    *(volatile uint32_t *)(_frame + 980) = rec;
    uint32_t u = ext_082943e8(d, 1u, (uint32_t)(uintptr_t)(_frame + 976),
                              arg3);
    if (u == 0)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = 0u;
    ext_081fc2e4(0x0830F7C8u, 0x0602A331u, 1u, u);
    return u;
}
