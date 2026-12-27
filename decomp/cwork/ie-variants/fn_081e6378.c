/*
 * app_fn_081E6378 -- S865 stock function at 0x081E6378.
 *
 * Task IE (2026-12-27) source-level variant: hand-minimised
 * form of the shipped gen_band register-machine render. The
 * render's flag bookkeeping (int64 shift models of each cmp)
 * and frame save/restore of r4-r6 are render scaffolding;
 * the observable behaviour is the branch structure below,
 * transcribed from the render block by block (paths through
 * L081e6390 return 0xDEADBEEF after the two ext calls, with
 * the second call receiving the first call's result and the
 * same r1/r2/r3 the render holds). Proof is the fw-opt
 * adjudication of this source (see RESULTS-IE /
 * adjudication-ie.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e608c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e6378(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14230358u;
    if (g > a0) {
        uint32_t base = 0x14206EB4u + a0 * 28u;
        uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(base + 8u);
        if (w8 > a1) {
            uint32_t w4 = *(volatile uint32_t *)(uintptr_t)(base + 4u);
            if (w4 > a2) {
                uint32_t t = *(volatile uint32_t *)(uintptr_t)base;
                return w4 * a1 + (a2 + t);
            }
        }
        {
            uint32_t r = ext_08309e10(0x0833936Cu, 0x0601B608u, 3u, a0);
            ext_081e608c(r, 0x0601B608u, 3u, a0);
        }
        return 0xDEADBEEFu;
    }
    {
        uint32_t r = ext_08309e10(0x0833936Cu, 0x0601B5C0u, 2u, a0);
        ext_081e608c(r, 0x0601B5C0u, 2u, a0);
    }
    return 0xDEADBEEFu;
}
