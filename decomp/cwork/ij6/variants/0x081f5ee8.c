/*
 * app_fn_081F5EE8 -- S865 stock function at 0x081f5ee8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 952 is a real call buffer.
 * It submits the descriptor tail through ext_082665c0,
 * returns 3 for a null record or a zero +5 halfword,
 * probes the record through ext_0823a03c (storing the
 * boolean at +976 and, on failure, an ext_081cb184 byte
 * at +977), fills the descriptor from the record fields
 * (+3/+4 bytes, +5 halfword, +7 byte, a1) and submits it
 * through ext_081f7592, returning its result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7592(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823a03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f5ee8(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_082665c0((uint32_t)(uintptr_t)(_frame + 952) + 0x18u, 0, 0x1Eu, arg3);
    if (rec == 0)
        return 3;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(rec + 5);
    if (hw == 0)
        return 3;
    uint32_t v = ext_0823a03c((uint32_t)(uintptr_t)(_frame + 952) + 0x1Au,
                              0x1Cu, 1, hw);
    *(uint8_t *)(_frame + 976) = (uint8_t)(v != 0);
    if (v == 0) {
        uint32_t w = ext_081cb184((uint32_t)(uintptr_t)(_frame + 952) + 0x1Au,
                                  0x1Cu, 1, 0);
        *(uint8_t *)(_frame + 977) = (uint8_t)w;
    }
    *(uint32_t *)(_frame + 964) = *(volatile uint8_t *)(uintptr_t)(rec + 7);
    *(uint32_t *)(_frame + 960) = *(volatile uint16_t *)(uintptr_t)(rec + 5);
    *(uint32_t *)(_frame + 956) = *(volatile uint8_t *)(uintptr_t)(rec + 4);
    *(uint32_t *)(_frame + 952) = *(volatile uint8_t *)(uintptr_t)(rec + 3);
    *(uint32_t *)(_frame + 968) = arg1;
    uint32_t hw2 = *(volatile uint16_t *)(uintptr_t)(rec + 1);
    return ext_081f7592((uint32_t)(uintptr_t)(_frame + 952) + 0x18u,
                        0x1Eu, 2, hw2);
}
