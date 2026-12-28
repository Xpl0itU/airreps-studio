/*
 * app_fn_0823E438 -- S865 stock function at 0x0823e438.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: two callees receive frame
 * pointers (_frame + 976 and _frame + 972) and one frame
 * word is stored before them; those accesses are
 * transcribed verbatim rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823a03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830647e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823e438(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 972) = 0u;
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 976), 0u, 0x18u, a3);
    uint32_t t = ext_0823a03c((uint32_t)(uintptr_t)(_frame + 972),
                              0x1Cu, 1u, a3);
    uint32_t c2 = 1;
    if (t != 0) {
        ext_08306348(a0, 0x08316770u, 1u, a3);
    } else {
        uint32_t s = ext_083063e4((uint32_t)(uintptr_t)(_frame + 972),
                                  0x2Eu, 1u, a3);
        if (s == 0) {
            ext_08306348(a0, 0x0831677Bu, 1u, a3);
        } else {
            c2 = s + 1;
            ext_08306348(a0, 0x08316777u, c2, a3);
        }
    }
    uint32_t va = ext_083063e4(a0, 0x2Eu, c2, a3);
    uint32_t vb = ext_0830647e(a0, 0x2Eu, c2, a3);
    if (va == 0 || vb == 0)
        return vb;
    ext_083062e0(a1, (vb - va) & 0xFFu, va + 1, a3);
    return ext_08306348(a2, 0x0832D4F3u, vb + 1, a3);
}
