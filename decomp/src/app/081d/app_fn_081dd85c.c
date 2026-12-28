/*
 * app_fn_081DD85C -- S865 stock function at 0x081dd85c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores are
 * dead saves, so the frame is dropped. Note the render
 * loads its fourth argument register from its (zero) link
 * register save, so every call in the chain takes 0 as its
 * fourth argument, and the chain's second argument after
 * the branch is the word at G + 12 on both arms. The
 * function returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0eee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de284(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de2f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de7d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de81c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de8fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dec90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dedf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dd85c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x1420A7F8u;
    ext_0830a300(0x08339318u, 0x06010BF9u, 1u, 0u);
    ext_081de2f4(0u, 1u, 1u, 0u);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)G;
    uint32_t w12;
    if (b != 0) {
        ext_081de850(2u, 1u, 1u, 0u);
        w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 12);
        ext_081de81c(0u, w12, 1u, 0u);
    } else {
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 8);
        ext_081de7d0(w8, 1u, 1u, 0u);
        w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 12);
        ext_081de81c(1u, w12, 1u, 0u);
        ext_081de850(0u, w12, 1u, 0u);
    }
    uint32_t t = ext_081de8fc(1u, w12, 1u, 0u);
    t = ext_081de284(t, w12, 1u, 0u);
    ext_081db650(1u, w12, 1u, 0u);
    ext_081dec90(1u, w12, 1u, 0u);
    ext_081dedf8(0u, w12, 1u, 0u);
    ext_081de2f4(1u, 0u, 1u, 0u);
    ext_08309280(0xAu, 0u, 1u, 0u);
    ext_081d0eee(1u, 0u, 1u, 0u);
    ext_08309280(0x7D0u, 0u, 1u, 0u);
    ext_08309e10(0x08339318u, 0x06010C49u, 0u, 0u);
    ext_081de2f4(0u, 1u, 0u, 0u);
    ext_081dedf8(0u, 1u, 0u, 0u);
    ext_081de2f4(0u, 0u, 0u, 0u);
    return 0;
}
