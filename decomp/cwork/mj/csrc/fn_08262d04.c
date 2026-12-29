/*
 * app_fn_08262D04 -- S865 stock function at 0x08262d04.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The argument registers are tracked explicitly (r0v-r3v):
 * several calls receive whatever the preceding calls and
 * loads left in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d717c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d719c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08262d04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = a1;
    uint32_t ptr = (uint32_t)(uintptr_t)&slot;
    uint32_t r0v, r1v, r2v, r3v = a3;
    uint32_t v = ext_081d7148(a0, a1, a2, a3);
    if (v != 0) {
        r0v = ext_08309260(0x08338C18u, 0x060BF649u, 0u, a3);
        r1v = 0x060BF649u;
        r2v = 0u;
    } else {
        r0v = v;
        r1v = a1;
        r2v = a2;
    }
    uint32_t str7 = 0x060BF686u;
    uint32_t str8 = 0x08338C18u;
    uint32_t idx = 0x1Fu;
    for (;;) {
        idx = (idx - 1u) & 0xFFu;
        if (idx != 0) {
            uint32_t t = ext_081d719c(ptr, r1v, r2v, r3v);
            r0v = t;
            if (t != 0) {
                r0v = ext_08309260(str8, str7, 0u, r3v);
                r1v = str7;
                r2v = 0u;
            }
            continue;
        }
        int32_t lim = (int32_t)(a1 + 3u) >> 2;
        uint32_t str9 = 0x060BF6C3u;
        str8 = 0x08338C18u;
        uint32_t ctr = 0;
        for (;;) {
            int32_t s5 = (int32_t)(ctr << 24) >> 24;
            if (s5 >= lim) return ext_081d717c(r0v, r1v, r2v, r3v);
            uint32_t t = ext_081d719c(ptr, r1v, r2v, r3v);
            r0v = t;
            if (t != 0) {
                r0v = ext_08309260(str8, str9, 0u, r3v);
                r1v = str9;
                r2v = 0u;
            }
            uint32_t w = slot;
            r3v = w;
            uint32_t p = a0 + ((uint32_t)s5 << 2);
            *(volatile uint8_t *)(uintptr_t)p = (uint8_t)w;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1)
                = (uint8_t)(w >> 8);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2)
                = (uint8_t)(w >> 16);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 3)
                = (uint8_t)(w >> 24);
            ctr += 1u;
        }
    }
}
