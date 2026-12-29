/*
 * app_fn_08210F54 -- S865 stock function at 0x08210f54.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the entry argument words
 * are stored at frame + 1000/1004/1008, the byte at
 * frame + 1004 is tested, rewritten and reloaded, and
 * frame + 1004 is passed to two callees.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820ecd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210eaa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08210f54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    uint32_t nxt = a0 + 0x00000008u;
    if (nxt == 0)
        ext_08267e20(0x06075526u + 0x00000040u, 0x06075526u, 0x00000284u, a3);
    uint32_t slot = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    uint32_t v = ext_08210e70(nxt, slot, 0x00000001u, a3);
    if (v == 0
        || (*(volatile uint8_t *)(_frame + 1004) & 0x000000F0u) != 0x000000F0u) {
        *(volatile uint8_t *)(_frame + 1004) = (uint8_t)0x000000FAu;
        ext_08210eaa(nxt, slot, 0x00000001u, 0x000000FAu);
    }
    uint32_t b2 = *(volatile uint8_t *)(_frame + 1004);
    ext_08309260(0x08339484u, 0x06075594u, 0x00000001u, b2);
    return ext_0820ecd4(
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 164),
        *(volatile uint8_t *)(_frame + 1004) & 0x0000000Fu,
        0x00000001u, b2);
}
