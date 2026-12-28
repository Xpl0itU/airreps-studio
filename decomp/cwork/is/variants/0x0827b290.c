/*
 * build_frame_record_submit__0827b290 -- S865 stock function at 0x0827b290.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 992
 * is built in place from the arguments and passed to the
 * final callee. The return value is that callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t build_frame_record_submit__0827b290(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 0)
        ext_081fc7fc(0u, 0x060DAB07u + 0x0000004Au, 0x060DAB07u,
                     0x000003BFu);
    *(volatile uint8_t *)(_frame + 992) = (uint8_t)0x00000009u;
    *(volatile uint8_t *)(_frame + 993) = (uint8_t)a1;
    *(volatile uint16_t *)(_frame + 994) = (uint16_t)a3;
    *(volatile uint32_t *)(_frame + 996) = a2;
    return ext_0827aa78(a0, (uint32_t)(uintptr_t)(_frame + 992), 0u,
                        0x00000009u);
}
