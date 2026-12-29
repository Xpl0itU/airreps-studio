/*
 * app_fn_08274D3C -- S865 stock function at 0x08274d3c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 984
 * is built in place, its byte at frame + 999 is reloaded
 * for the range test, and frame + 1000 is passed to the
 * second callee of the shared tail. The shared tail's
 * argument registers are path-dependent and are tracked
 * in v1/v3/v4; its return value is the middle callee's
 * result, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08274d3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint8_t *)(_frame + 999) = (uint8_t)a0;
    *(volatile uint32_t *)(_frame + 984) = a0;
    uint32_t e0 = ext_081fc2e4(0x0830F803u, 0x06047CB4u, 0x00000002u, a1);
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14241518u + 348) == 0)
        return 0x03FFFFF5u;
    uint32_t b = *(volatile uint8_t *)(_frame + 999);
    uint32_t t = (b - 1u) & 0xFFu;
    if (t > 0x000000EEu && a1 == 0) {
        *(volatile uint32_t *)(_frame + 984) = 0x000000EFu;
        ext_081fc310(0x0830F803u, 0x06047C4Du, 0x00000002u, 0x00000001u);
        return 0x03FFFFF1u;
    }
    uint32_t v1, v3, v4;
    if (a1 == 1u) {
        *(volatile uint16_t *)(_frame + 1000) = (uint16_t)0x203Du;
        *(volatile uint8_t *)(_frame + 1002) = (uint8_t)0u;
        *(volatile uint8_t *)(_frame + 1003) = (uint8_t)0u;
        *(volatile uint8_t *)(_frame + 1004) = (uint8_t)0u;
        *(volatile uint8_t *)(_frame + 1005) = (uint8_t)0u;
        *(volatile uint8_t *)(_frame + 1006) = (uint8_t)0u;
        v1 = 0u;
        v3 = 0x203Du;
        v4 = 0u;
    } else {
        *(volatile uint16_t *)(_frame + 1000) = (uint16_t)0x203Cu;
        *(volatile uint8_t *)(_frame + 1002) = (uint8_t)1u;
        v3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Fu;
        *(volatile uint32_t *)(_frame + 1003) = v3;
        v1 = 0x06047CB4u;
        v4 = b | 0x00030000u;
    }
    ext_082832d0(e0, v1, 0x00000002u, v3);
    uint32_t m = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u,
                              v4, 0x08273E95u, v3);
    ext_082832ec(m, v4, 0x08273E95u, v3);
    return m;
}
