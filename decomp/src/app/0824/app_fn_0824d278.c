/*
 * app_fn_0824D278 -- S865 stock function at 0x0824d278.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained: the
 * descriptor words at _frame + 992..+1000 are built
 * exactly as the render builds them. It runs
 * ext_082fd880 / ext_082fcedc, feeds the second result
 * into ext_082fd768 (logging through ext_08309e10 on
 * success), builds the frame descriptor from the block
 * at 0x1423AF58 (signed +8 halfword, +4 word, +2 byte),
 * logs it through ext_08309260, clears the block's +0
 * and +10 bytes, and either returns a final log (id
 * 0x060A7AC9) when the +1 byte is zero, or runs
 * ext_081fdb00 / ext_0824d120 and returns the closing
 * log (id 0x060A7B04) result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d120(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcedc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd768(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824d278(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = arg1;
    *(uint32_t *)(_frame + 1000) = arg2;
    *(uint32_t *)(_frame + 1004) = arg3;

    ext_082fd880(2, arg1, arg2, arg3);
    uint32_t v = ext_082fcedc(0x0824D205u, 0x7Fu, 0, arg3);
    *(uint32_t *)(_frame + 992) = 0;
    uint32_t v2 = ext_082fd768(v, v, v, 0x1423AF60u);
    if (v2 != 0)
        ext_08309e10(0x08339008u, 0x060A7A1Cu, 1, v2);
    uint32_t base = 0x1423AF58u;
    *(uint32_t *)(_frame + 1000) =
        (uint32_t)(int32_t)*(volatile int16_t *)(uintptr_t)(base + 8);
    *(uint32_t *)(_frame + 996) =
        *(volatile uint32_t *)(uintptr_t)(base + 4);
    *(uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)(uintptr_t)(base + 2);
    uint32_t lv = ext_08309260(0x08339008u, 0x060A7A6Eu, 4,
                               *(volatile uint8_t *)(uintptr_t)(base + 1));
    uint32_t b1 = *(volatile uint8_t *)(uintptr_t)(base + 1);
    *(volatile uint8_t *)(uintptr_t)base = 0;
    *(volatile uint8_t *)(uintptr_t)(base + 10) = 0;
    if (b1 == 0)
        return ext_08309260(0x08339008u, 0x060A7AC9u, b1, b1);
    uint32_t v3 = ext_081fdb00(lv, 0x060A7A6Eu, 4, b1);
    *(uint32_t *)(_frame + 992) =
        (uint32_t)(int32_t)*(volatile int16_t *)(uintptr_t)(base + 8);
    *(uint32_t *)(_frame + 996) = 0;
    uint32_t v4 = ext_0824d120(0, 1,
                               *(volatile uint8_t *)(uintptr_t)(base + 2),
                               *(volatile uint32_t *)(uintptr_t)(base + 4));
    *(uint32_t *)(_frame + 992) = v4;
    return ext_08309260(0x08339008u, 0x060A7B04u, 2, v3);
}
