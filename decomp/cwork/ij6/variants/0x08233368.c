/*
 * app_fn_08233368 -- S865 stock function at 0x08233368.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the word at _frame + 1024 (past the zeroed half) is
 * read verbatim, as the render reads it. It zeroes the
 * word at that pointer and at a3, sums the a2 words at
 * a1 + 4 with stride 8, stores the sum at the pointer,
 * and runs ext_081e2b94 on the byte at 0x1423553C: on
 * success it stores the sum at a3 and returns the
 * result; on failure it stores a1 at a0 and 0 at a3 and
 * returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08233368(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = arg1;
    *(uint32_t *)(_frame + 1000) = arg2;

    uint32_t p = *(uint32_t *)(_frame + 1024);
    *(volatile uint32_t *)(uintptr_t)p = 0;
    *(volatile uint32_t *)(uintptr_t)arg3 = 0;
    uint32_t sum = 0;
    for (uint32_t i = 0; i != arg2; i++)
        sum += *(volatile uint32_t *)(uintptr_t)(arg1 + 4 + (i << 3));
    *(volatile uint32_t *)(uintptr_t)p = sum;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x1423553Cu;
    uint32_t v = ext_081e2b94(b, 0x0830EECCu,
                              (uint32_t)(uintptr_t)(_frame + 992) + 4u,
                              0x1423553Cu);
    if (v != 0) {
        *(volatile uint32_t *)(uintptr_t)arg3 = sum;
        return v;
    }
    *(volatile uint32_t *)(uintptr_t)arg0 =
        *(uint32_t *)(_frame + 996);
    *(volatile uint32_t *)(uintptr_t)arg3 = 0;
    return 0;
}
