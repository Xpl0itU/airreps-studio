/*
 * app_fn_0825A02C -- S865 stock function at 0x0825A02C.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render copies the
 * 22-byte constant block at 0x0830ACB4 into its frame and
 * passes that address to the last call; the local array
 * below is the same construction (offsets are from the
 * array base, the render's frame + 976). The small values
 * stored at offsets 9/10/14/15 are the render's IT-block
 * results: 1 when the tested byte is nonzero, else 2, with
 * offset 15 (path A) / offset 10 (path B) overwritten by 4
 * when the middle call does not return 2. Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259ef4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a02c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08225ed0(a0, a1, a2, a3);
    uint8_t buf[22];
    uint32_t src = 0x0830ACB4u;
    uint32_t dst = (uint32_t)(uintptr_t)buf;
    uint32_t lastw1 = 0;
    while (src != 0x0830ACB4u + 0x10u) {
        uint32_t w0 = *(volatile uint32_t *)(uintptr_t)src;
        lastw1 = *(volatile uint32_t *)(uintptr_t)(src + 4u);
        *(uint32_t *)(uintptr_t)dst = w0;
        *(uint32_t *)(uintptr_t)(dst + 4u) = lastw1;
        dst += 8u;
        src += 8u;
    }
    uint32_t tailw = *(volatile uint32_t *)(uintptr_t)src;
    *(uint32_t *)(uintptr_t)dst = tailw;
    *(uint16_t *)(uintptr_t)(dst + 4u)
        = *(volatile uint16_t *)(uintptr_t)(src + 4u);
    uint32_t b0 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1);
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 2);
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 3);
    if (v == 1u) {
        buf[9] = (uint8_t)b0;
        buf[14] = (uint8_t)b2;
        uint32_t f1 = b1 != 0 ? 1u : 2u;
        uint32_t f2 = b3 != 0 ? 1u : 2u;
        buf[10] = (uint8_t)f1;
        uint32_t r = ext_081fe100(tailw, f1, b2, b3);
        if (r != 2u)
            f2 = 4u;
        buf[15] = (uint8_t)f2;
    } else {
        uint32_t f2 = b3 != 0 ? 1u : 2u;
        buf[9] = (uint8_t)b2;
        uint32_t r = ext_081fe100(tailw, lastw1, b2, b3);
        buf[14] = (uint8_t)b0;
        if (r != 2u)
            f2 = 4u;
        uint32_t f3 = b1 != 0 ? 1u : 2u;
        buf[10] = (uint8_t)f2;
        buf[15] = (uint8_t)f3;
    }
    buf[19] = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
    uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);
    uint32_t last;
    if (b5 != 0) {
        last = 1u;
    } else {
        uint32_t x = (uint32_t)(buf[10] | buf[15]);
        last = (x & 1u) != 0 ? 2u : 4u;
    }
    buf[20] = (uint8_t)last;
    return ext_08259ef4(a0, (uint32_t)(uintptr_t)buf, 0x16u, last);
}
