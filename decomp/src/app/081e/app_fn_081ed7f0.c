/*
 * app_fn_081ED7F0 -- S865 stock function at 0x081ed7f0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: five words are copied
 * from the constant table into the frame record at
 * frame + 988, which is passed to two callees, and the
 * word at frame + 980 is stored and reloaded across the
 * middle calls exactly as the render does.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4838(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ed7f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t src = 0x0830A508u;
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 0) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 8) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 12) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 12);
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 16) = w4;
    uint32_t v = ext_081fd440(0u, 0x00009210u, 0x081F4941u, w4);
    if (v != 0)
        return ext_08309e10(0x083393DCu, 0x06021C4Cu, 0x00000001u, v);
    *(volatile uint32_t *)(_frame + 980) = 0u;
    uint32_t t = ext_081fa474(0x00000006u, dst, 0x081F4941u, w4);
    ext_081f4838(t, dst, 0x081F4941u, w4);
    uint32_t saved = *(volatile uint32_t *)(_frame + 980);
    return ext_081f4500(0x14230E28u, 0x081ED595u, saved, saved);
}
