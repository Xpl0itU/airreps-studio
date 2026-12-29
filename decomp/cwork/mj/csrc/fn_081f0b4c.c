/*
 * app_fn_081F0B4C -- S865 stock function at 0x081f0b4c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 960 and byte flags are kept at
 * _frame + 996..999, so the frame and its stores
 * stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0142(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0514(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f05a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4646(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f0b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t gval = *(volatile uint32_t *)(uintptr_t)0x14230E48u;
    *(volatile uint32_t *)(_frame + 996) = 0u;
    uint32_t v1 = ext_081effd4(a0, a1, a2, 0x14230E48u);
    if (gval == 0 || a0 == 0) return 0x0Bu;
    uint32_t err = 0;
    uint32_t v2 = ext_081f0142(v1, a1, a2, 0x14230E48u);
    if (v2 != 0) {
        uint32_t v3 = ext_081f0514(0u, a1, a2, 0x14230E48u);
        if (v3 == 0) {
            err = 9u;
        } else {
            uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
            uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
            *(volatile uint8_t *)(_frame + 998) = (uint8_t)b5;
            uint32_t b6 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
            *(volatile uint8_t *)(_frame + 997) = (uint8_t)b0;
            *(volatile uint8_t *)(_frame + 999) = (uint8_t)b6;
            if (v1 == 3u) {
                uint32_t b13 = *(volatile uint8_t *)(
                    (uint8_t *)(uintptr_t)gval + 13);
                uint32_t b14 = *(volatile uint8_t *)(
                    (uint8_t *)(uintptr_t)gval + 14);
                if (b0 != 0) {
                    ext_081f4646(0u, b13, b14, b6);
                    ext_081f05a0(0u, b13, b14, b6);
                } else {
                    uint32_t t = ext_081f4646(1u, b13, b14, b6);
                    ext_081f0654(t, b13, b14, b6);
                }
            }
        }
    }
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2);
    *(volatile uint8_t *)(_frame + 996) = (uint8_t)err;
    if (h == 0) return err;
    *(volatile uint32_t *)(_frame + 980)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)(_frame + 972) = h;
    *(volatile uint32_t *)(_frame + 976) = 0u;
    *(volatile uint32_t *)(_frame + 964) = 1u;
    *(volatile uint32_t *)(_frame + 968)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    *(volatile uint32_t *)(_frame + 984) = 1u;
    *(volatile uint32_t *)(_frame + 960) = 2u;
    ext_081f7474((uint32_t)(uintptr_t)(_frame + 960) + 0x24u, 4u, 2u, 4u);
    return err;
}
