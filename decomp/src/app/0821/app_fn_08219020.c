/*
 * app_fn_08219020 -- S865 stock function at 0x08219020.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 976 is a real call buffer
 * for ext_08218f68 / ext_08218fb8. It zeroes the
 * descriptor, probes it through ext_08218f68
 * (0x03FFFFF1 on failure), patches it by mode -- mode 1
 * sets the +990 byte to the source byte OR 0xA0, mode 2
 * copies the source byte to +996, mode 0 stores the
 * source byte OR 0xA000 as the +988 halfword -- submits
 * it through ext_08218fb8, heads the descriptor with the
 * entry handle and the source byte, logs through
 * ext_08309260 and returns the ext_08218fb8 result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08218f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08219020(uint32_t arg0, uint32_t mode, uint32_t src, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 988) = 0;
    *(uint32_t *)(_frame + 992) = 0;
    *(uint32_t *)(_frame + 996) = 0;

    uint32_t v = ext_08218f68(arg0, (uint32_t)(uintptr_t)(_frame + 976) + 0xCu,
                              0xCu, 0);
    if (v == 0)
        return 0x03FFFFF1u;
    uint32_t c3 = 0;
    if (mode == 1) {
        c3 = *(volatile uint8_t *)(uintptr_t)src | ~0x5Fu;
        *(uint8_t *)(_frame + 990) = (uint8_t)c3;
    } else if (mode == 2) {
        c3 = *(volatile uint8_t *)(uintptr_t)src;
        *(uint8_t *)(_frame + 996) = (uint8_t)c3;
    } else if (mode == 0) {
        c3 = *(volatile uint8_t *)(uintptr_t)src | 0xA000u;
        *(uint16_t *)(_frame + 988) = (uint16_t)c3;
    }
    v = ext_08218fb8(arg0, (uint32_t)(uintptr_t)(_frame + 976) + 0xCu,
                     0xCu, c3);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)src;
    *(uint32_t *)(_frame + 976) = arg0;
    *(uint32_t *)(_frame + 980) = b;
    ext_08309260(0x08339484u, 0x0607C3FEu, 4, mode);
    return v;
}
