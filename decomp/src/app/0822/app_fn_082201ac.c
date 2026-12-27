/*
 * app_fn_082201AC -- S865 stock function at 0x082201AC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's loop walks
 * 0x20-byte records from a2 while a1 (stored once in its
 * frame) exceeds the index, unsigned. Two of its registers
 * carry values across the loop that a structured form has
 * to track explicitly: the first argument of the next
 * record call is the previous record's output cursor, and
 * the exit call receives whatever the last loop call left
 * in the argument registers (tracked as x1/x2/last). Its
 * per-record frame stores are never reloaded and are not
 * reproduced. Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082200bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082201ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t limit = a1;
    ext_08309260(0x08338C88u, 0x06083495u, 0u, a3);
    uint32_t last = ext_0821ec18(0x08338C88u, 0x06083495u, 0u, a3);
    uint32_t x1 = 0x06083495u;
    uint32_t x2 = 0u;
    uint32_t self = a0;
    uint32_t src = a2;
    uint32_t n = 0;
    while (limit > n) {
        uint32_t dst = ext_082200bc(self, src, x2, limit);
        uint32_t h20 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 20);
        *(volatile uint16_t *)(uintptr_t)dst = (uint16_t)h20;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 2)
            = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 22);
        uint32_t b24 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 24);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 4)
            = (uint8_t)b24;
        uint32_t b25 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 25);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 5)
            = (uint8_t)b25;
        last = ext_08309260(0x08338C88u, 0x060834DEu, 4u, h20);
        x1 = 0x060834DEu;
        x2 = 4u;
        uint32_t cur = dst + 6u;
        b25 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 25);
        if (b25 != 0) {
            uint32_t nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 28)
                + 4u;
            uint32_t cnt = 0;
            for (;;) {
                uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 25);
                if (!(b > cnt))
                    break;
                cur = ext_082200bc(cur, nxt, x2, b);
                uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)nxt - 4);
                *(volatile uint16_t *)(uintptr_t)cur = (uint16_t)h;
                cur += 2u;
                last = ext_08309260(0x08338C88u, 0x060834DEu + 0x74u, 1u, h);
                x1 = 0x060834DEu + 0x74u;
                x2 = 1u;
                cnt += 1u;
                nxt += 0x18u;
            }
        }
        self = cur;
        n += 1u;
        src += 0x20u;
    }
    ext_0821ec48(last, x1, x2, limit);
    return self;
}
