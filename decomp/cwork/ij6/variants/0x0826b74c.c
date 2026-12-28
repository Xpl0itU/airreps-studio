/*
 * app_fn_0826B74C -- S865 stock function at 0x0826b74c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A guarded chunked transfer:
 * status 3 when the byte at 0x142413E9 is zero, 4 when
 * ext_0826ae26 fails, 5 when the byte at 0x142413EC is
 * zero, 2 when any table guard fails (zero a2/a3, zero
 * base at 0x142412B8, zero limit at 0x142412AC, base +
 * top at 0x142412B0 above the limit, or a zero
 * accumulator word). Otherwise it moves the a3 total in
 * chunks of at most 0xBB8 through ext_0826b6fc, advancing
 * the accumulator word at a1 by 10 per chunk with
 * ext_081e5472 submissions, and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5472(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ae26(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b6fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826b74c(uint32_t arg0, uint32_t acc, uint32_t arg2, uint32_t total)
{
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x142413E8u + 1);
    if (b == 0)
        return 3;
    if (ext_0826ae26(arg0, acc, arg2, b) == 0)
        return 4;
    if (arg2 == 0 || total == 0)
        return 2;
    if (*(volatile uint8_t *)(uintptr_t)(0x142413EBu + 1) == 0)
        return 5;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x142412B8u;
    if (base == 0)
        return 2;
    uint32_t lim = *(volatile uint32_t *)(uintptr_t)0x142412ACu;
    if (lim == 0)
        return 2;
    uint32_t sum = base + *(volatile uint32_t *)(uintptr_t)0x142412B0u;
    if (sum > lim)
        return 2;
    uint32_t cur0 = *(volatile uint32_t *)(uintptr_t)acc;
    if (cur0 == 0)
        return 2;
    uint32_t c2 = cur0, c3 = sum;
    uint32_t rem = total;
    while (rem != 0) {
        uint32_t chunk = (rem > 0xBB8u) ? 0xBB8u : rem;
        uint32_t nrem = (rem > 0xBB8u) ? rem - 0xBB8u : 0;
        ext_0826b6fc(arg0, chunk, c2, c3);
        uint32_t cur = *(volatile uint32_t *)(uintptr_t)acc;
        ext_081e5472(cur, 0x14240698u, 0xAu, c3);
        uint32_t cur2 = *(volatile uint32_t *)(uintptr_t)acc;
        uint32_t nw = cur2 + 0xAu;
        *(volatile uint32_t *)(uintptr_t)acc = nw;
        ext_081e5472(nw, arg2, chunk, cur2);
        uint32_t after = *(volatile uint32_t *)(uintptr_t)acc;
        arg2 += chunk;
        *(volatile uint32_t *)(uintptr_t)acc = chunk + after;
        c2 = chunk;
        c3 = after;
        rem = nrem;
    }
    return 0;
}
