/*
 * app_fn_0828B604 -- S865 stock function at 0x0828b604.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The dispatch is on the first
 * byte of the argument record minus 6, exactly as the
 * render's switch.
 * The frame array is retained: several arms build a small
 * record in it and pass its address to a callee; those
 * stores are transcribed verbatim rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08289520(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b32c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b488(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828b604(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t d = *(volatile uint8_t *)(uintptr_t)a1 - 6u;
    if (d > 13u)
        return 0;
    switch (d) {
    case 0: {
        uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint32_t *)(_frame + 1008) = a0;
        *(volatile uint8_t *)(_frame + 1012) = (uint8_t)b4;
        ext_081fd558(0x30000009u, 0u,
                     (uint32_t)(uintptr_t)(_frame + 1008), b4);
        break;
    }
    case 2: {
        uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 100) = (uint8_t)b4;
        ext_08289520(0x0832DA88u, a0 + 0x5Bu, 9u, a1);
        break;
    }
    case 3:
        ext_0828b488(a0, a1, d, a1);
        break;
    case 7: {
        uint32_t h4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint32_t *)(_frame + 1008) = a0;
        *(volatile uint32_t *)(_frame + 1012) = h4;
        ext_081fd558(0x30000008u, 0u,
                     (uint32_t)(uintptr_t)(_frame + 1008), h4);
        break;
    }
    case 10: {
        uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 90) = (uint8_t)b4;
        ext_0828b32c(a0, 0x400u, 1u, b4);
        break;
    }
    case 12: {
        uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint32_t *)(_frame + 1008) = a0;
        *(volatile uint16_t *)(_frame + 1013) = 0u;
        *(volatile uint8_t *)(_frame + 1015) = 0u;
        *(volatile uint8_t *)(_frame + 1012) = (uint8_t)b4;
        ext_081fd558(0x3000001Cu, 0u,
                     (uint32_t)(uintptr_t)(_frame + 1008), b4);
        break;
    }
    case 13: {
        uint32_t h4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(volatile uint32_t *)(_frame + 1008) = a0;
        *(volatile uint16_t *)(_frame + 1014) = 0u;
        *(volatile uint16_t *)(_frame + 1012) = (uint16_t)h4;
        ext_081fd558(0x3000001Du, 0u,
                     (uint32_t)(uintptr_t)(_frame + 1008), h4);
        break;
    }
    default:
        break;
    }
    return 0;
}
