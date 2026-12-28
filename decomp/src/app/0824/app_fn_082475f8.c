/*
 * app_fn_082475F8 -- S865 stock function at 0x082475f8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 store, as the render
 * performs them. When the word at 0x1423ADA8 is zero it
 * returns 100; when the byte at 0x142077E8 + 18 is set it
 * logs through ext_08309260 and returns 101; otherwise it
 * runs ext_081ce8a0 / ext_082473e0 / ext_08309280, calls
 * the function pointer stored behind the word's +28
 * pointer with the 0x14207828 block (marking its +2 byte
 * 7 first), marks the +21 byte 7 and returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082473e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082475f8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;

    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1423ADA8u;
    if (w == 0)
        return 0x64u;
    uint32_t b18 = *(volatile uint8_t *)(uintptr_t)(0x142077E8u + 18);
    if (b18 != 0) {
        *(uint32_t *)(_frame + 1000) = b18;
        ext_08309260(0x08339008u, 0x060A23E3u, 2, w);
        return 0x65u;
    }
    uint32_t v = ext_081ce8a0(2, 1, b18, w);
    v = ext_082473e0(v, 1, b18, w);
    v = ext_08309280(0xAu, 1, b18, w);
    uint32_t inner = *(volatile uint32_t *)(uintptr_t)(w + 28);
    uint32_t fn = *(volatile uint32_t *)(uintptr_t)inner;
    *(volatile uint8_t *)(uintptr_t)(0x14207828u + 2) = 7;
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)fn)(
        0x14207828u, 1, b18, fn);
    *(volatile uint8_t *)(uintptr_t)(0x142077E8u + 21) = 7;
    return 1;
}
