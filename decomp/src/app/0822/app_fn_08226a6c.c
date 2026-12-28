/*
 * app_fn_08226A6C -- S865 stock function at 0x08226a6c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 808 is built and submitted.
 * It submits the descriptor through ext_082665c0, seeds
 * the +824/+825 bytes from the word at 0x14235220 (its
 * first two bytes) or with 0xC at +825 when the word is
 * zero, writes the call result and two zero words at
 * +808/+812/+816, runs ext_0822644c and returns 0.
 * Entry arguments are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08226a6c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t v = ext_082665c0((uint32_t)(uintptr_t)(_frame + 808) + 0x10u,
                              0, 0xC0u,
                              (uint32_t)(uintptr_t)(_frame + 808) + 0x10u);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14235220u;
    if (p != 0) {
        *(uint8_t *)(_frame + 825) =
            *(volatile uint8_t *)(uintptr_t)(p + 1);
        *(uint8_t *)(_frame + 824) =
            (uint8_t)(int8_t)*(volatile uint8_t *)(uintptr_t)p;
    } else {
        *(uint8_t *)(_frame + 825) = 0xCu;
    }
    *(uint32_t *)(_frame + 808) = v;
    *(uint32_t *)(_frame + 812) = 0;
    *(uint32_t *)(_frame + 816) = 0;
    ext_0822644c(1, 0, 0, 0x13u);
    return 0;
}
