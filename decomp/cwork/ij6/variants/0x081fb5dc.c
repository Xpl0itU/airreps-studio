/*
 * app_fn_081FB5DC -- S865 stock function at 0x081fb5dc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 960 is passed to
 * ext_081fb43a. It submits the descriptor through
 * ext_082665c0, takes the signed byte at a2 as a length,
 * stores 3 at +968 and runs ext_081fb482, stores the
 * length at +960 and runs ext_081fb43a / ext_081fb462,
 * stores the length again and returns the ext_081fb402
 * result on a2 + 0x84.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb402(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb43a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb462(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb482(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fb5dc(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_082665c0((uint32_t)(uintptr_t)(_frame + 960) + 0xCu, 0, 0x1Cu, arg3);
    uint32_t len = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)arg2;
    *(uint32_t *)(_frame + 968) = 3;
    ext_081fb482(arg0, arg1, arg2, 3);
    *(uint32_t *)(_frame + 960) = len;
    ext_081fb43a(arg0, arg0, (uint32_t)(uintptr_t)(_frame + 960) + 8u, len);
    ext_081fb462(arg0, arg0, arg1, arg2);
    *(uint32_t *)(_frame + 960) = len;
    return ext_081fb402(arg0, arg0, arg2 + 0x84u, len);
}
