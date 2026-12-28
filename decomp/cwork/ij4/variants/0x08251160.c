/*
 * app_fn_08251160 -- S865 stock function at 0x08251160.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 984
 * is built in place and its word at frame + 1000 is the
 * second callee's first argument. The byte at a0 + 1 is
 * loaded twice, exactly as the render does.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08251160(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    *(volatile uint32_t *)(_frame + 984) = b;
    ext_08309260(0x08339008u, 0x060ABE29u, 0x00000002u, b);
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) != 0) {
        *(volatile uint32_t *)(_frame + 1004) = 0u;
        *(volatile uint32_t *)((uint8_t *)(_frame + 1004) + 4) = 0u;
        *(volatile uint32_t *)(_frame + 1012) = 0u;
        *(volatile uint32_t *)(_frame + 1000) = 0x0000000Bu;
        ext_08256ac0((uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u,
                     0x1423AFECu, 0x00000002u, 0x0000000Bu);
    }
    *(volatile uint32_t *)(_frame + 992) = 0u;
    *(volatile uint32_t *)((uint8_t *)(_frame + 992) + 4) = 0x00000FA0u;
    *(volatile uint32_t *)(_frame + 984) = 0u;
    *(volatile uint32_t *)((uint8_t *)(_frame + 984) + 4) = 0u;
    return ext_0824079c(0u, 0x00000004u, 0x00000001u, 0x00000012u);
}
