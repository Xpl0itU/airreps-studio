/*
 * app_fn_08271CDC -- S865 stock function at 0x08271cdc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 1000
 * is built in place (entry words, then the tag halfword
 * and zero bytes) and its address (frame + 1008) is
 * passed to the send callee; the result is parked in the
 * record and returned, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08271cdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1000) = a0;
    *(volatile uint32_t *)(_frame + 1004) = a1;
    *(volatile uint32_t *)(_frame + 1008) = a2;
    *(volatile uint32_t *)(_frame + 1012) = a3;
    ext_082832d0(a0, a1, a2, a3);
    ext_081fc2e4(0x0830F803u, 0x0604A4C4u, 0u, a3);
    *(volatile uint16_t *)(_frame + 1008) = (uint16_t)0x0000200Eu;
    *(volatile uint8_t *)(_frame + 1010) = (uint8_t)0u;
    *(volatile uint8_t *)(_frame + 1011) = (uint8_t)0u;
    *(volatile uint8_t *)(_frame + 1012) = (uint8_t)0u;
    *(volatile uint8_t *)(_frame + 1013) = (uint8_t)0u;
    *(volatile uint8_t *)(_frame + 1014) = (uint8_t)0u;
    uint32_t v = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 1000)
                                  + 0x00000008u,
                              0u, 0x08272405u, 0x0000200Eu);
    *(volatile uint32_t *)(_frame + 1004) = v;
    ext_082832ec(v, 0u, 0x08272405u, 0x0000200Eu);
    return *(volatile uint32_t *)(_frame + 1004);
}
