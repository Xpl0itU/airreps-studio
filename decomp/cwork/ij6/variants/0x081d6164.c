/*
 * app_fn_081D6164 -- S865 stock function at 0x081d6164.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: a descriptor
 * block at _frame + 976 is built by ext_081d4c04
 * evaluations (clamped to 0x3FF), submitted through
 * ext_081d4cd8 / ext_081d4d40, then published halfword by
 * halfword to the block at 0x14209E00 and pushed out
 * through paired ext_081d1588 calls. The mode byte at
 * 0x14209F1C selects the descriptor source and whether
 * the second evaluation runs; a nonzero byte at
 * 0x14209EF4 skips straight to publishing. All entry
 * parameters are overwritten or only forwarded.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d6164(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_081d4cd8(0x2002u, (uint32_t)(uintptr_t)(_frame + 984), 0x10u, arg3);
    if (*(volatile uint8_t *)(uintptr_t)(0x14209EF1u + 3) == 0) {
        uint32_t mode = *(volatile uint8_t *)(uintptr_t)0x14209F1Cu;
        uint32_t sel = (mode == 1)
            ? *(volatile uint16_t *)(uintptr_t)0x14209F1Au
            : *(volatile uint16_t *)(uintptr_t)(0x14209EF1u + 4);
        *(volatile uint32_t *)(_frame + 976) = sel;
        uint32_t v = ext_081d4c04(*(volatile uint16_t *)(uintptr_t)0x14209F12u,
                                  *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 2),
                                  *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 4),
                                  *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 6));
        if ((int32_t)v >= 0x3FF)
            v = 0x3FFu;
        v &= 0xFFFFu;
        *(volatile uint16_t *)(_frame + 984) = (uint16_t)v;
        *(volatile uint16_t *)(_frame + 988) = (uint16_t)v;
        *(volatile uint16_t *)(_frame + 992) = (uint16_t)v;
        *(volatile uint16_t *)(_frame + 996) = (uint16_t)v;
        uint32_t mode2 = *(volatile uint8_t *)(uintptr_t)0x14209F1Cu;
        uint32_t c3 = mode2;
        if (mode2 == 1) {
            *(volatile uint32_t *)(_frame + 976) =
                *(volatile uint16_t *)(uintptr_t)(0x14209EF1u + 4);
            v = ext_081d4c04(*(volatile uint16_t *)(uintptr_t)0x14209F12u,
                             *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 2),
                             *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 4),
                             *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 6));
            if ((int32_t)v >= 0x3FF)
                v = 0x3FFu;
            v &= 0xFFFFu;
            *(volatile uint16_t *)(_frame + 986) = (uint16_t)v;
            *(volatile uint16_t *)(_frame + 990) = (uint16_t)v;
            *(volatile uint16_t *)(_frame + 992) = (uint16_t)v;
            *(volatile uint16_t *)(_frame + 998) = (uint16_t)v;
            c3 = *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 6);
        }
        ext_081d4d40(0x2002u, (uint32_t)(uintptr_t)(_frame + 984), 0x10u, c3);
    }
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 42) = *(volatile uint16_t *)(_frame + 988);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 52) = *(volatile uint16_t *)(_frame + 992);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 62) = *(volatile uint16_t *)(_frame + 996);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 40) = *(volatile uint16_t *)(_frame + 986);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 50) = *(volatile uint16_t *)(_frame + 990);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 32) = *(volatile uint16_t *)(_frame + 984);
    *(volatile uint16_t *)(uintptr_t)(0x14209E00u + 70) = *(volatile uint16_t *)(_frame + 998);
    ext_081d1588(0x310u, 0x3FFu, 0, *(volatile uint16_t *)(_frame + 984));
    ext_081d1588(0x310u, 1, 0xFu, 1);
    ext_081d1588(0x312u, 0x3FFu, 0, *(volatile uint16_t *)(_frame + 988));
    ext_081d1588(0x312u, 1, 0xFu, 1);
    ext_081d1588(0x314u, 0x3FFu, 0, *(volatile uint16_t *)(_frame + 992));
    ext_081d1588(0x314u, 1, 0xFu, 1);
    ext_081d1588(0x316u, 0x3FFu, 0, *(volatile uint16_t *)(_frame + 996));
    return ext_081d1588(0x316u, 1, 0xFu, 1);
}
