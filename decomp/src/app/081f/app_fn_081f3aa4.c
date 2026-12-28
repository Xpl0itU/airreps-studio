/*
 * app_fn_081F3AA4 -- S865 stock function at 0x081f3aa4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: callees receive pointers
 * into the work record at _frame + 960 and fill it; every
 * frame read and store is transcribed verbatim rather than
 * modelled. The loop runs exactly four iterations (the
 * head test exits only at 4), so the tail call's second
 * and fourth arguments are the last iteration's bit and
 * offset base, tracked here as prev2/prev3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ee06a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f424a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f3aa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x14206FE4u;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t v0 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 6) >> 4;
    uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 5);
    *(volatile uint32_t *)(_frame + 960) = b5;
    uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 12);
    uint32_t obj = ext_081f424a(v0, 0x5Du, hw, 0x41u);
    if (obj == 0)
        return 0;
    uint32_t out = obj + 0x15u;
    uint32_t prev2 = 0, prev3 = 0x41u;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    for (uint32_t i = 0; i < 4; i++) {
        uint32_t bit = (b4 >> i) & 1u;
        uint32_t off = i << 1;
        uint32_t base2 = obj + off;
        if (bit != 0) {
            ext_081dd604(i, (uint32_t)(uintptr_t)(_frame + 972), bit, prev3);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 5) =
                *(volatile uint16_t *)(_frame + 974);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 13) =
                *(volatile uint16_t *)(_frame + 976);
            *(volatile uint8_t *)(uintptr_t)out =
                (uint8_t)(int32_t)(*(volatile int8_t *)(_frame + 982));
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 25) =
                *(volatile uint16_t *)(_frame + 984);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 33) =
                *(volatile uint16_t *)(_frame + 978);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 41) =
                *(volatile uint16_t *)(_frame + 986);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 49) =
                *(volatile uint16_t *)(_frame + 988);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 36) =
                *(volatile uint8_t *)(_frame + 990);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 40) =
                *(volatile uint8_t *)(_frame + 972);
        } else {
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 5) = 0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 13) = 0u;
            *(volatile uint8_t *)(uintptr_t)out = 0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 25) = 0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 33) = 0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 41) = 0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 49) = 0u;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 36) = 0u;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)out + 40) = 0u;
        }
        prev2 = bit;
        prev3 = base2;
        out += 1u;
        b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    }
    *(volatile uint8_t *)(uintptr_t)obj = 0u;
    ext_0830a0c0(0u, (uint32_t)(uintptr_t)(_frame + 968), prev2, prev3);
    uint32_t fw = *(volatile uint32_t *)(_frame + 968);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1) = fw;
    uint32_t b5b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 5);
    uint32_t ret = ext_081ee06a(obj, b5b, 0u, fw);
    if (ret != 0)
        ret = ext_081f4288(obj, b5b, 0u, fw);
    uint32_t b20 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 20);
    if (b20 != 0)
        return ret;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)G;
    if (w == 0)
        return ret;
    *(volatile uint32_t *)(_frame + 960) = 0u;
    ext_08309850(w, 3u, 0u, 0u);
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)G;
    *(volatile uint32_t *)(_frame + 960) = 0u;
    ret = ext_08309850(w2, 5u, 0u, 0u);
    *(volatile uint32_t *)(uintptr_t)G = 0u;
    return ret;
}
