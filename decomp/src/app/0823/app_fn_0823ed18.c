/*
 * app_fn_0823ED18 -- S865 stock function at 0x0823ed18.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 968
 * is passed to callees and two of its bytes are stored on
 * the main path. The argument registers at the shared
 * tail differ between the main path, the two failure
 * entries and the alternate path; they are tracked in
 * v1/v2/v3 exactly as the render leaves them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0f8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dd64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ebe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823ecc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ed18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_081e479c(0x0609FA16u, a1, a2, a3);
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    ext_082665c0(rec, 0u, 0x00000014u, a3);
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14239FE8u;
    uint32_t res5;
    uint32_t v1, v2, v3;
    int main_path = 0;
    uint32_t w4 = 0;
    if (g != 0) {
        *(volatile uint32_t *)(_frame + 968) = 0u;
        uint32_t c = ext_08309850(g, 0x00000003u, 0u, 0u);
        if (c == 1) {
            main_path = 1;
            *(volatile uint8_t *)(uintptr_t)0x0428FD28u = (uint8_t)c;
            *(volatile uint8_t *)(_frame + 985) = (uint8_t)0u;
            w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x142077A4u + 4);
            *(volatile uint8_t *)(_frame + 981) = (uint8_t)w4;
            ext_0823dff0(rec, 0x00000003u, 0u, w4);
            uint32_t e = ext_0823dd64(
                *(volatile uint32_t *)(uintptr_t)0x14239FE8u, 0u, 0u, w4);
            res5 = ext_0823ebe4(e, 0u, 0u, w4);
            v1 = 0u; v2 = 0u; v3 = w4;
        } else {
            v1 = 0x00000003u; v2 = 0u; v3 = 0u;
        }
    } else {
        v1 = 0u; v2 = 0x00000014u; v3 = a3;
    }
    if (!main_path) {
        ext_081e479c(0x0609FA29u, v1, v2, v3);
        res5 = ~0x00000002u;
    }
    if (a0 != 0) {
        uint32_t h = ext_0823ecc4(
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x1423A026u + 13),
            v1, v2, 0x1423A026u);
        ext_081e479c(0x0609FA4Du, h, v2, 0x1423A026u);
        ext_081d0f8c((h != 0) ? 0x00000001u : 0u, h, v2, 0x1423A026u);
    } else {
        ext_081d0f8c(0x00000005u, v1, v2, v3);
    }
    return ext_08309260(0x08338F0Cu, 0x0609FA78u, 0x00000001u, res5);
}
