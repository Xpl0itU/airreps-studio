/*
 * app_fn_082CE5DC -- S865 stock function at 0x082ce5dc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +992 store, as the render performs
 * them. A state handler on the record's first byte: state
 * 1 builds a node through ext_082abd14, stamps it from
 * the list head at 0x14242DCC (the +680 halfword, the
 * +641 byte, the state at +643), submits it through
 * ext_082abc2c and returns 0 (2 when the build fails);
 * state 0 runs the ext_082d29cc / ext_08309150 /
 * ext_082ce220 / ext_082d31c8 chain on the head, sets the
 * state byte to 1 and returns 1; any other state logs
 * through ext_08267dd4 and returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d29cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ce5dc(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = rec;
    *(uint32_t *)(_frame + 996) = arg1;
    *(uint32_t *)(_frame + 1000) = arg2;

    uint32_t state = *(volatile uint8_t *)(uintptr_t)rec;
    if (state == 1) {
        uint32_t node = ext_082abd14(5, 0xE9u, arg2, arg3);
        if (node == 0)
            return 2;
        uint32_t dst = node + *(volatile uint16_t *)(uintptr_t)node;
        uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        *(volatile uint8_t *)(uintptr_t)(dst + 3) = 0;
        *(volatile uint8_t *)(uintptr_t)(dst + 2) = (uint8_t)state;
        uint32_t inner = *(volatile uint32_t *)(uintptr_t)(head + 680);
        *(volatile uint16_t *)(uintptr_t)(dst + 4) =
            *(volatile uint16_t *)(uintptr_t)inner;
        uint32_t b641 = *(volatile uint8_t *)(uintptr_t)(head + 641);
        *(volatile uint8_t *)(uintptr_t)(dst + 6) = (uint8_t)b641;
        *(volatile uint8_t *)(uintptr_t)(head + 643) = (uint8_t)state;
        ext_082abc2c(node, b641, head, dst);
        return 0;
    }
    if (state != 0) {
        ext_08267dd4(0x0832E881u, 0x08330604u, 0x2B2u, arg3);
        return 1;
    }
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t v = ext_082d29cc(head + 0x334u, 0xFC5Bu, 2, arg3);
    uint32_t c1 = 0xFC5Bu, c2 = 2;
    if (v == 0) {
        ext_08267dd4(0x0832E881u, 0x08330604u, 0x285u, arg3);
        c1 = 0x08330604u;
        c2 = 0x285u;
    }
    ext_08309150(v, c1, c2, arg3);
    uint32_t b251 = *(volatile uint8_t *)(uintptr_t)(0x14242DCCu + 251);
    ext_082ce220(head, b251, c2, arg3);
    *(uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)(uintptr_t)(head + 5);
    ext_082d31c8(head + 0x2E8u, rec, 0, 0x57u);
    *(volatile uint8_t *)(uintptr_t)rec = 1;
    return 1;
}
