/*
 * app_fn_082CD3B8 -- S865 stock function at 0x082cd3b8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The dispatch byte is loaded
 * twice in the render (once for the first call's argument,
 * once for the dispatch); both loads are kept.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cd3b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x14242DCCu;
    uint32_t st = *(volatile uint8_t *)(uintptr_t)a0;
    ext_081fd344(0u, 0x0605AAEEu, 1u, st);
    uint32_t W = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t tgt = W + 0x2E8u;
    uint32_t st2 = *(volatile uint8_t *)(uintptr_t)a0;
    if (st2 == 1) {
        uint32_t b130 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 130);
        if (b130 != 0) {
            ext_081fd344(0u, 0x0605C7E9u, 0u, st);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 86) = 0u;
            *(volatile uint8_t *)(uintptr_t)a0 = 2u;
            return 2;
        }
        (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 5);
        ext_082d31c8(tgt, a0, 0u, 0x4Eu);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 88) = 0x40u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 86) = 0u;
        *(volatile uint8_t *)(uintptr_t)a0 = 2u;
        return 1;
    }
    if (st2 == 2) {
        uint32_t ret;
        uint32_t c3 = st;
        uint32_t b130 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 130);
        if (b130 == 0) {
            ret = 0;
        } else {
            uint32_t q = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 56);
            if (q != 0) {
                uint32_t nib = *(volatile uint8_t *)((uint8_t *)(uintptr_t)q
                                                     + 5) & 0xF0u;
                c3 = nib;
                if (nib == 0x60u)
                    ext_081fd28a(0u, 0x0605AAEEu, 1u, nib);
            }
            uint32_t p = *(volatile uint32_t *)(uintptr_t)G;
            if (ext_082cc2c8(p, 0x0605AAEEu, 1u, c3) == 0) {
                ret = 2;
            } else {
                *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 130) = 0u;
                ret = 0;
            }
        }
        uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 116);
        if (v != 0) {
            ext_08309150(v, 0x0605AAEEu, 1u, c3);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 116) = 0u;
            c3 = 0;
        }
        v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 92);
        if (v != 0) {
            ext_08309150(v, 0x0605AAEEu, 1u, c3);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 92) = 0u;
            c3 = 0;
        }
        v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 96);
        if (v != 0) {
            ext_08309150(v, 0x0605AAEEu, 1u, c3);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 96) = 0u;
        }
        *(volatile uint8_t *)(uintptr_t)0x142465CC = 0u;
        return ret;
    }
    if (st2 != 0) {
        ext_08267dd4(0x0832E881u, 0x083305ECu, 0x93Eu, st);
        return 1;
    }
    uint32_t p = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t r = ext_082d2ac4(p + 0x334u, 0xFDBAu, 1u, st);
    uint32_t c1 = 0xFDBAu, c2 = 1u;
    if (r == 0) {
        ext_08267dd4(0x0832E881u, 0x083305ECu, 0x8F2u, st);
        c1 = 0x083305ECu;
        c2 = 0x8F2u;
    }
    ext_08309150(r, c1, c2, st);
    (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 5);
    ext_082d31c8(tgt, a0, 0u, 0x4Du);
    *(volatile uint8_t *)(uintptr_t)a0 = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 86) = 1u;
    return 1;
}
