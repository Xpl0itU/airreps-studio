/*
 * app_fn_08270700 -- S865 stock function at 0x08270700.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It logs through ext_081fc2e4.
 * A nonzero entry runs ext_082706cc on the word at a1
 * only when it equals 1 and returns 0. A zero entry runs
 * ext_082706c4 (returning 0x14000006 on success), then
 * ext_082828f4, stores its result at a1 + 4, and returns
 * 0x14000042 when that is zero, else 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082706c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082706cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08270700(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    ext_081fc2e4(0x0830F809u, 0x06044CC3u, 1, arg0);
    if (arg0 != 0) {
        if (arg0 == 1)
            ext_082706cc(*(volatile uint32_t *)(uintptr_t)arg1,
                         0x06044CC3u, 1, arg0);
        return 0;
    }
    uint32_t v = ext_082706c4(*(volatile uint32_t *)(uintptr_t)arg1,
                              0x06044CC3u, 1, arg0);
    if (v != 0)
        return 0x14000006u;
    uint32_t w = ext_082828f4(0xBu, 0x0832C2A5u, 0x29u, arg0);
    *(volatile uint32_t *)(uintptr_t)(arg1 + 4) = w;
    if (w == 0)
        return 0x14000042u;
    return 0;
}
