/*
 * app_fn_082EDBA0 -- S865 stock function at 0x082edba0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arm transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The body is fixed-point arithmetic with no memory
 * access; the render's frame spill slots are dead, so no
 * frame is retained. The two arms are the same
 * computation with the two reduced values swapped, and
 * the saturation is the render's signed minimum against
 * 0x7FFF. The sh_asr helper is the plain arithmetic
 * shift written out.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ec2de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec3ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ed67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ed6ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082edba0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t x0 = ext_082ed6ae(a0, a0, a3, a3);
    uint32_t y0 = ext_082ed6ae(a1, a1, a3, a3);
    int32_t x = (int32_t)(int16_t)ext_082ec2de(x0 + 1, a1, a3, a3);
    int32_t y = (int32_t)(int16_t)ext_082ec2de(y0 + 1, a1, a3, a3);
    int32_t out;
    if (x > y) {
        uint32_t t1 = ext_082ec3ac((uint32_t)x, a1, a3, a3);
        uint32_t t2 = ext_082ec3ac((uint32_t)x, a1, a3, a3);
        uint32_t s = (uint32_t)y << 0x0Fu;
        uint32_t lo = t2 & 0xFFFFu;
        uint32_t y1 = (uint32_t)((int32_t)y >> 1);
        uint32_t prod1 = y1 * (uint32_t)((int32_t)t1 >> 0x10);
        uint32_t prod2 = lo * y1;
        uint32_t t3 = ext_082ec3ac((uint32_t)x, a1, a3, a3);
        s &= 0xFFFFu;
        uint32_t prod3 = s * (uint32_t)((int32_t)t3 >> 0x10);
        uint32_t acc = (uint32_t)((int32_t)prod2 >> 0x0F) + (prod1 << 1)
            + (uint32_t)((int32_t)prod3 >> 15);
        uint32_t cl = ((int32_t)acc <= 0x7FFF) ? acc : 0x7FFFu;
        uint32_t w = ext_082ed67c((uint32_t)(int32_t)(int16_t)cl, a1, a3, a3);
        out = (int32_t)((int32_t)(w << 15) >> 16);
    } else {
        uint32_t t1 = ext_082ec3ac((uint32_t)y, a1, a3, a3);
        uint32_t t2 = ext_082ec3ac((uint32_t)y, a1, a3, a3);
        uint32_t s = (uint32_t)x << 0x0Fu;
        uint32_t lo = t2 & 0xFFFFu;
        uint32_t x1 = (uint32_t)((int32_t)x >> 1);
        uint32_t prod1 = x1 * (uint32_t)((int32_t)t1 >> 0x10);
        uint32_t prod2 = lo * x1;
        uint32_t t3 = ext_082ec3ac((uint32_t)y, a1, a3, a3);
        s &= 0xFFFFu;
        uint32_t prod3 = s * (uint32_t)((int32_t)t3 >> 0x10);
        uint32_t acc = (uint32_t)((int32_t)prod2 >> 0x0F) + (prod1 << 1)
            + (uint32_t)((int32_t)prod3 >> 15);
        uint32_t cl = ((int32_t)acc <= 0x7FFF) ? acc : 0x7FFFu;
        uint32_t w = ext_082ed67c((uint32_t)(int32_t)(int16_t)cl, a1, a3, a3);
        out = (int32_t)(int16_t)(0x6488u - (uint32_t)((int32_t)w >> 1));
    }
    int32_t res = (int32_t)(int16_t)out * (int32_t)(int16_t)0x517D;
    return (uint32_t)(res >> 0x0F);
}
