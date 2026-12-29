/*
 * app_fn_08245044 -- S865 stock function at 0x08245044.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the entry argument words
 * are stored at frame + 1008/1012/1016 and four bytes of
 * the second word are then overwritten in place before
 * frame + 1012 is passed to the callee. All stores are
 * transcribed in the render's order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08247060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245044(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = a0;
    *(uint32_t *)(_frame + 1012) = a1;
    *(uint32_t *)(_frame + 1016) = a2;
    if (a0 == 0)
        return 0xFFFFFFFFu;
    uint32_t hm1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) - 1u;
    *(volatile uint8_t *)(_frame + 1013) = (uint8_t)hm1;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint8_t *)(_frame + 1012) = (uint8_t)((int32_t)hm1 >> 8);
    *(volatile uint8_t *)(_frame + 1014) = (uint8_t)(b4 - 1u);
    uint32_t v = (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) - 1u)
                 & 0x0000003Fu;
    *(volatile uint8_t *)(_frame + 1015) = (uint8_t)v;
    return ext_08247060(0x0000004Du,
                        (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u,
                        0x00000004u, v);
}
