/*
 * app_fn_082200BC -- S865 stock function at 0x082200bc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the byte-unpack stores into _frame + 936..+992 are part
 * of the shipped behaviour. It probes through
 * ext_0821ec18, logs the record's first byte through
 * ext_08309260 and dispatches on it: above 2 it logs id
 * 0x06083454 and returns the record; 2 submits 4 bytes
 * through ext_08309de0, logs the +4 word (id 0x060833C8)
 * and returns record + 5; 1 submits 2 bytes, logs the +4
 * halfword (id 0x0608340E) and returns record + 3; 0
 * submits the byte area, unpacks record bytes +5..+19
 * into the frame words, logs the +4 byte (id 0x06083362)
 * and returns record + 0x11. Every path ends with an
 * ext_0821ec48 call carrying the log arguments.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082200bc(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_0821ec18(rec, arg1, arg2, arg3);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)arg1;
    uint32_t v = ext_08309260(0x08338C88u, 0x0608331Au, 1, b0);
    uint32_t out;
    if (b0 > 2u) {
        v = ext_08309260(0x08338C88u, 0x06083454u, 1, b0);
        ext_0821ec48(v, 0x06083454u, 1, b0);
        return rec;
    }
    *(volatile uint8_t *)(uintptr_t)rec = (uint8_t)b0;
    out = rec + 1;
    if (b0 == 2u) {
        ext_08309de0(rec + 1, arg1 + 4, 4, b0 - 2);
        uint32_t w4 = *(volatile uint32_t *)(uintptr_t)(arg1 + 4);
        v = ext_08309260(0x08338C88u, 0x060833C8u, 1, w4);
        ext_0821ec48(v, 0x060833C8u, 1, w4);
        return rec + 5;
    }
    if (b0 == 1u) {
        ext_08309de0(rec + 1, arg1 + 4, 2, b0 - 2);
        uint32_t h4 = *(volatile uint16_t *)(uintptr_t)(arg1 + 4);
        v = ext_08309260(0x08338C88u, 0x0608340Eu, b0, h4);
        ext_0821ec48(v, 0x0608340Eu, b0, h4);
        return rec + 3;
    }
    if (b0 != 0) {
        ext_0821ec48(v, 0x0608331Au, 1, b0 - 2);
        return out;
    }
    ext_08309de0(rec + 1, rec + 1, 0x10u, b0 - 2);
    for (uint32_t k = 0; k < 15u; k++)
        *(uint32_t *)(_frame + 936 + 4 * k) =
            *(volatile uint8_t *)(uintptr_t)(arg1 + 5 + k);
    uint32_t bb4 = *(volatile uint8_t *)(uintptr_t)(arg1 + 4);
    v = ext_08309260(0x08338C88u, 0x06083362u, 0x10u, bb4);
    ext_0821ec48(v, 0x06083362u, 0x10u, bb4);
    return rec + 0x11u;
}
