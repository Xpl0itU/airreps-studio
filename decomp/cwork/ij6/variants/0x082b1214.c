/*
 * app_fn_082B1214 -- S865 stock function at 0x082b1214.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 store, as the render
 * performs them. A state handler on the record's first
 * byte: 1 returns 0; any other nonzero logs through
 * ext_08267dd4 (id 0x5DC) and returns 1; 0 records the
 * head's +5 byte (head word at 0x14242404), submits the
 * head + 0x20C through ext_082d31c8, sets the state to
 * 1, submits the head + 0x190 through ext_082af598
 * (logging id 0x5D6 on failure) and returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b1214(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = rec;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;

    uint32_t state = *(volatile uint8_t *)(uintptr_t)rec;
    if (state == 1)
        return 0;
    if (state != 0) {
        ext_08267dd4(0x0832E881u, 0x0832FA22u, 0x5DCu, state);
        return 1;
    }
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    *(uint32_t *)(_frame + 1000) =
        *(volatile uint8_t *)(uintptr_t)(head + 5);
    ext_082d31c8(head + 0x20Cu, rec, 2, 0x28u);
    *(volatile uint8_t *)(uintptr_t)rec = 1;
    uint32_t v = ext_082af598(
        *(volatile uint32_t *)(uintptr_t)0x14242404u + 0x190u,
        0x3Eu, 2, 0x28u);
    if (v == 0)
        ext_08267dd4(0x0832E881u, 0x0832FA22u, 0x5D6u, 0x28u);
    return 1;
}
