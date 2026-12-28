/*
 * app_fn_082A5498 -- S865 stock function at 0x082a5498.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores are
 * dead saves, so the frame is dropped. The two probe calls
 * take the argument triple the earlier flow leaves in the
 * render's registers, tracked here as c1/c2/c3. The
 * function returns the first call's result on every path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298dcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298de4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cfa94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cfd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a5498(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t = ext_082cfd14(a0, a1, a2, a3);
    *(volatile uint8_t *)(uintptr_t)0x14245373u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x142465FDu = 0u;
    *(volatile uint8_t *)(uintptr_t)0x142465CCu = 0u;
    *(volatile uint8_t *)(uintptr_t)0x14242F08u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x142423F5u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x142423F3u = 0u;
    *(volatile uint8_t *)(uintptr_t)0x142423EFu = 0u;
    if (t != 0)
        return t;
    uint32_t u = ext_08309150(a0, a1, 0x142423EFu, 0u);
    u = ext_082cfa94(u, a1, 0x142423EFu, 0u);
    u = ext_08298dcc(u, a1, 0x142423EFu, 0u);
    uint32_t c1 = a1, c2 = 0x142423EFu, c3 = 0u;
    if (u != 0) {
        ext_081fd344(t, 0x06059CF8u, 1u, u);
        ext_08267dd4(0x0832E881u, 0x0832F0BFu, 0xF4u, u);
        c1 = 0x0832F0BFu;
        c2 = 0xF4u;
        c3 = u;
    }
    uint32_t v = ext_08298de4(0x142088DCu, c1, c2, c3);
    if (v != 0) {
        uint32_t w = ext_08298de4(0x14242F20u, c1, c2, c3);
        if (w != 0)
            return t;
    }
    ext_08267dd4(0x0832E881u, 0x0832F0BFu, 0xF9u, c3);
    return t;
}
