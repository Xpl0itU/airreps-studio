/*
 * app_fn_082693B0 -- S865 stock function at 0x082693b0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A record validator: the word
 * at +0 must be 0xFF00A5A5, the word at +516 must be
 * 0x5A5A00FF, the word at +4 must equal the entry a0,
 * and the XOR of the words at +16/+20/+24/+32/+36/+40/
 * +44/+48/+52/+500/+504 must equal the word at +508;
 * any mismatch returns 0. A valid record is passed to ext_081e4fc4 and its
 * output words are compared against the record words at
 * +52..+496, logging a mismatch through ext_0826774c;
 * returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082693b0(uint32_t arg0, uint32_t rec, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    if (*(volatile uint32_t *)(uintptr_t)rec != 0xFF00A5A5u)
        return 0;
    if (*(volatile uint32_t *)(uintptr_t)(rec + 516) != 0x5A5A00FFu)
        return 0;
    if (*(volatile uint32_t *)(uintptr_t)(rec + 4) != arg0)
        return 0;
    uint32_t w32 = *(volatile uint32_t *)(uintptr_t)(rec + 32);
    uint32_t x = *(volatile uint32_t *)(uintptr_t)(rec + 20);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 24);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 500);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 504);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 36);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 44);
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 52);
    uint32_t w16 = *(volatile uint32_t *)(uintptr_t)(rec + 16);
    uint32_t w40 = *(volatile uint32_t *)(uintptr_t)(rec + 40);
    x ^= w16;
    x ^= w32;
    x ^= w40;
    x ^= *(volatile uint32_t *)(uintptr_t)(rec + 48);
    uint32_t w508 = *(volatile uint32_t *)(uintptr_t)(rec + 508);
    if (x != w508)
        return 0;
    uint32_t v = ext_081e4fc4(w32, x, w16, w508);
    uint32_t p = rec + 0x34u;
    uint32_t end = rec + 0x1F0u;
    while (p != end) {
        uint32_t wv = *(volatile uint32_t *)(uintptr_t)v;
        v += 4;
        uint32_t wp = *(volatile uint32_t *)(uintptr_t)(p + 4);
        p += 4;
        if (wp != wv) {
            ext_0826774c(0x0832AA78u, wp, wv, p);
            break;
        }
    }
    return 1;
}
