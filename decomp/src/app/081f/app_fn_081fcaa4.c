/*
 * app_fn_081FCAA4 -- S865 stock function at 0x081fcaa4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame slots are dead (the
 * entry arguments are stored but never read back), so no
 * frame is retained. Lazy one-time initialisation guarded
 * by the flag byte at 0x14231AAC: the cell at 0x142319C4 is
 * filled on first use, two listeners are notified, the
 * flag is set, and the constant 0x08338D68 is returned on
 * every path. All four entry arguments are unused.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stddef.h>

uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fcaa4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    if (*(volatile uint8_t *)(uintptr_t)0x14231AACu != 0)
        return 0x08338D68u;
    uint32_t cell = *(volatile uint32_t *)(uintptr_t)0x142319C4u;
    if (cell == 0)
        *(volatile uint32_t *)(uintptr_t)0x142319C4u =
            ext_08309920(0x0830FA29u, 0xFFFFu, 0, 0);
    ext_082665c0(0x142319CCu, 0, 0xE0u, cell);
    *(volatile uint8_t *)(uintptr_t)0x14231AACu = 1;
    ext_081fa474(1, 0x14207020u, 0xE0u, cell);
    return 0x08338D68u;
}
