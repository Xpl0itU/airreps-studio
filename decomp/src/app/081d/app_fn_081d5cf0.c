/*
 * app_fn_081D5CF0 -- S865 stock function at 0x081d5cf0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: callees receive pointers
 * into the record at _frame + 992 and the byte/halfword
 * reads at _frame + 1004..1014 afterwards are transcribed
 * verbatim from the frame, as the render reads them. The
 * adjustment is the render's ITTE arms (unsigned above
 * 0x1068: (hw + 0x1A4) & 0xFFFF, else 0x120C) and the
 * signed minimum with 7 is its IT arm on (value - 7).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d5cf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_081d4cd8(0x2007u, (uint32_t)(uintptr_t)(_frame + 992) + 0xCu, 4u,
                 a3);
    uint32_t t = ext_081d4da8(0x15Bu,
                              (uint32_t)(uintptr_t)(_frame + 992) + 0x10u,
                              7u, a3);
    if (t == 1) {
        uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)
                                           0x14209EF1u + 3);
        if (b3 == 0) {
            uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                                                 0x14209EF1u + 4);
            uint32_t f1 = *(volatile uint8_t *)(_frame + 1011);
            uint32_t f0 = *(volatile uint16_t *)(_frame + 1009);
            uint32_t v = (hw > 0x1068u) ? ((hw + 0x1A4u) & 0xFFFFu)
                                        : 0x120Cu;
            uint32_t hw2 = *(volatile uint16_t *)(_frame + 1012);
            *(volatile uint16_t *)(_frame + 1004) = (uint16_t)v;
            *(volatile uint32_t *)(_frame + 992) = v;
            uint32_t b14 = *(volatile uint8_t *)(_frame + 1014);
            uint32_t u = ext_081d4c04(f0, f1, hw2, b14);
            if ((int32_t)(u - 7u) >= 0)
                u = 7u;
            *(volatile uint16_t *)(_frame + 1006) = (uint16_t)u;
            ext_081d4d40(0x2007u,
                         (uint32_t)(uintptr_t)(_frame + 992) + 0xCu, 4u,
                         b14);
        }
    } else {
        return t;
    }
    uint32_t hw3 = *(volatile uint16_t *)(_frame + 1006);
    return ext_081d1588(0x326u, 7u, 0xCu, hw3);
}
