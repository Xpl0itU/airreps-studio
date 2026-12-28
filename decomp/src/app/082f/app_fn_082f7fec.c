/*
 * app_fn_082F7FEC -- S865 stock function at 0x082f7fec.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 888
 * is built in place and its addresses are passed to three
 * callees. The first-argument validity test is
 * transcribed as the render's exact range and bit tests.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082358fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f7fec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 1) {
        uint32_t v = ext_082358fc(a0, a1, a2, a3);
        if (v != 0) {
            ext_08235900(0u, 0x060957A9u, a0, a0);
            return 2;
        }
    }
    *(volatile uint32_t *)(_frame + 904) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    *(volatile uint32_t *)(_frame + 900) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 9);
    *(volatile uint32_t *)(_frame + 896) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    *(volatile uint32_t *)(_frame + 892) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    *(volatile uint32_t *)(_frame + 888) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8);
    ext_08235900(0u, 0x06097697u, 0x00000006u, a0);
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 888) + 0x0000001Cu,
                 0u, 0x0000005Cu, a0);
    *(volatile uint32_t *)(_frame + 916) = 0x00000008u;
    *(volatile uint16_t *)(_frame + 920) = (uint16_t)a0;
    int ok;
    if (a0 == 0x00000100u)
        ok = 1;
    else if (a0 > 0x00000100u)
        ok = (a0 == 0x00000200u) || (a0 == 0x00002000u);
    else if (a0 - 1 > 7u)
        ok = 0;
    else
        ok = ((1u << a0) & 0x00000116u) != 0;
    if (!ok)
        return 0xFFFFFFFFu;
    ext_08309de0((uint32_t)(uintptr_t)(_frame + 888) + 0x00000024u,
                 a1, 0x00000054u, 0x00000008u);
    ext_08226b20(0xFFFFFFFFu,
                 (uint32_t)(uintptr_t)(_frame + 888) + 0x0000001Cu,
                 0x00000054u, 0x00000008u);
    return 0;
}
