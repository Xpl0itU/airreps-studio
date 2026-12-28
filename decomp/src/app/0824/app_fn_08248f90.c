/*
 * app_fn_08248F90 -- S865 stock function at 0x08248f90.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: a frame byte is passed to
 * the first callee by pointer and read back afterwards;
 * those accesses are transcribed verbatim rather than
 * modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082406d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249698(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08248f90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint8_t *)(_frame + 1007) = 0u;
    uint32_t r = ext_08249698(a0, (uint32_t)(uintptr_t)(_frame + 1007),
                              a2, a3);
    if (r == 0)
        return 0;
    uint32_t pp = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint8_t *)(uintptr_t)pp = 1u;
    pp = *(volatile uint32_t *)(uintptr_t)a0;
    uint8_t b = *(volatile uint8_t *)(_frame + 1007);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)pp + 3) = b;
    pp = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)(_frame + 992) = 0u;
    ext_082406d0(a0, 0x08249361u, 2u, pp);
    return ext_08309260(0x08339008u, 0x060A3A5Fu, 0u, pp);
}
