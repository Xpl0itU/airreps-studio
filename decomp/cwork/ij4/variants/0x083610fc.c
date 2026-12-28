/*
 * app_fn_083610FC -- S865 stock function at 0x083610fc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The frame is retained: the record at frame + 968 is
 * filled in place and its addresses are passed to four
 * callees. Odd store offsets (frame + 988 halfword, the
 * word at dst + 27) are transcribed verbatim.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361094(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083610fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t dst = a3;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 128);
    uint32_t n;
    if (w >= 0x000001E0u)
        n = 1;
    else
        n = (w != 0) ? (0x000001E0u / w) : 0u;
    uint32_t inner = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    uint32_t sum = *(volatile uint16_t *)((uint8_t *)(uintptr_t)inner + 10) + n;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 16) = (uint16_t)sum;
    ext_08361060(a1, n, (uint32_t)(uintptr_t)(_frame + 968), sum);
    uint32_t e = ext_0835e764(a2 + 0x00000044u,
                              (uint32_t)(uintptr_t)(_frame + 968),
                              (uint32_t)(uintptr_t)(_frame + 968), sum);
    uint32_t h64 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 64);
    uint32_t prod = h64 * 0x000004E2u;
    uint32_t q = ((prod != 0) ? (e / prod) : 0u) + 0x00000001u;
    q &= 0xFFFFu;
    *(volatile uint32_t *)(_frame + 984) =
        (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 68)
         + ((h64 * q) << 2)) & ~0xF0000000u;
    *(volatile uint16_t *)(_frame + 988) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 72);
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16);
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 24);
    uint32_t h20 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 20);
    *(volatile uint16_t *)(_frame + 996) = (uint16_t)h20;
    ext_0835ea44((uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u,
                 (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u,
                 (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u, h20);
    uint32_t e2 = ext_0835e764((uint32_t)(uintptr_t)(_frame + 968),
                  (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u,
                  (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u, h20);
    ext_08361094(e2, dst + 0x00000012u,
                 (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u, h20);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 20) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 64);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 27) =
        *(volatile uint32_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 31) = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16) + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 32) = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16) + 5);
    uint32_t b6 = *(volatile uint8_t *)
        ((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16) + 6);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 33) = (uint8_t)b6;
    uint32_t res = ext_08342ba0(dst + 0x00000016u,
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a2 + 16) + 0x0000000Cu,
        0x00000005u, b6);
    uint32_t bits = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 660) >> 5;
    uint32_t old = *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 26);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 26) = (uint8_t)
        ((old & ~0x000000E0u) | ((bits << 5) & 0x000000E0u));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 34) = (uint16_t)
        (q + *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 88));
    return res;
}
