/*
 * app_fn_081FEA6C -- S865 stock function at 0x081fea6c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the second allocation call
 * receives _frame + 992 and the word stored at _frame + 984
 * is part of the record the callees see. The shared tail
 * call takes different second/fourth arguments on the two
 * paths that reach it, tracked here as arg2/arg3 exactly
 * as the render's registers flow.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fea68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820204c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f908(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fea6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(uintptr_t)0x14231F40u = a1;
    uint32_t o = ext_081fd5b8(a0, a1, a2, a3);
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 4);
    *(volatile uint32_t *)(_frame + 984) = w4;
    ext_08309260(0x08338C50u, 0x0605EEF6u, 2u, a1);
    uint32_t u = ext_0821f908(a0, a1, 2u, a1);
    uint32_t v = ext_0820204c(u, a1, 2u, a1);
    if (v != 2) {
        uint32_t w = ext_08221220(v, a1, 2u, a1);
        if (w == 0)
            return 0xDu;
    }
    uint32_t obj = ext_081fed7c(1u, a0, 2u, a1);
    uint32_t arg2 = 2u, arg3 = a1;
    if (obj == 0) {
        *(volatile uint32_t *)(_frame + 992) = 0u;
        *(volatile uint16_t *)(_frame + 996) = 0u;
        obj = ext_081fed7c(1u, (uint32_t)(uintptr_t)(_frame + 992), 2u, a1);
        if (obj == 0) {
            obj = ext_081feca4(0u, (uint32_t)(uintptr_t)(_frame + 992), 2u,
                               a1);
            if (obj == 0)
                return 0xDu;
            ext_08309260(0x08338C50u, 0x0605EF4Au, 0u, a1);
            uint32_t b18 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj
                                                 + 18);
            if (b18 == 3)
                ext_08275060(obj + 0xCu, 0x0605EF4Au, 0u, b18);
            ext_081fec5c(0u, obj, 0u, b18);
        }
        ext_0820c1fc(obj, 0u, 0x34u, a1);
        ext_0820c1e6(obj + 0xCu, a0, 6u, a1);
        uint32_t b36 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 36);
        uint32_t nb = b36 | 0x20u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 36) = (uint8_t)nb;
        arg2 = 6u;
        arg3 = nb;
    }
    uint32_t t = ext_081fea68(a0, a1, arg2, arg3);
    if (t == 0) {
        uint32_t b36 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 36);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 18) = 1u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 36) =
            (uint8_t)(b36 & ~0x20u);
        return 0xDu;
    }
    ext_081ff084(0u, 0u, arg2, arg3);
    return 1;
}
