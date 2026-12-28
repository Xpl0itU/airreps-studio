/*
 * app_fn_082833E8 -- S865 stock function at 0x082833e8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 760 is a real call buffer for
 * ext_08309de0 and ext_081fc368. A signed a1 above 252
 * takes the ext_081fc33c log path and returns -1;
 * otherwise the descriptor is stamped with 0x00FC1A00,
 * ext_08309de0 copies and ext_081fc368 closes with
 * a1 + 4, returning 0. a0/a3 roles are not establishable
 * and stay neutral (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082833e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    if ((int32_t)a1 > 252) {
        ext_081fc33c(0x0832E72Eu, 0x0604DE80u, 0, a3);
        return 0xFFFFFFFFu;
    }
    *(uint32_t *)(_frame + 760) = 0x00FC1A00u;
    ext_08309de0((uint32_t)(uintptr_t)(_frame + 764), a0, a1, 0x00FC1A00u);
    ext_081fc368(0, (uint32_t)(uintptr_t)(_frame + 760), a1 + 4, 0x00FC1A00u);
    return 0;
}
