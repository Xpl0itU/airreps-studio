/*
 * app_fn_0822D1FC -- S865 stock function at 0x0822d1fc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 944
 * is built and passed to callees on the mode-2 and mode-3
 * paths. The mode dispatch and the shared tail are
 * transcribed with the exact argument registers each
 * entry leaves; the tail's first callee takes the third
 * argument its entry path leaves in place (tracked in
 * tail_r3). The return value is 0 on every path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adda(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822d1e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822d1fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t obj = ext_0822adc0(0x00000408u, a1, a2, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) = 0u;
    uint32_t f10 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    uint32_t f24 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    ext_082665c0(f10, 0u, 0x00000014u, a3);
    ext_082665c0(f24, 0u, 0x00000014u, a3);
    uint32_t mode = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16);
    uint32_t tail_r3;
    if (mode == 3) {
        uint32_t s = ext_081cb184(0x08311FD6u, 0u, 0x00000014u, mode);
        ext_08306458(obj, 0x08311FD6u, s + 1, mode);
        uint32_t t = ext_081cb184(obj, 0x08311FD6u, s + 1, mode);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) = (uint16_t)t;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) =
            0x00000040u;
        ext_0822b1f4(obj, 0x08311FD6u, s + 1, mode);
        uint32_t u = ext_083062e0(obj, 0x00000400u, 0x08312824u, 0x0000000Fu);
        *(volatile uint32_t *)(_frame + 956) = u;
        ext_0822d1e8((uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu,
                     obj, 0x08312824u, 0x0000000Fu);
        tail_r3 = 0x0000000Fu;
    } else if (mode == 2) {
        uint32_t s = ext_081cb184(0x083123EFu, 0u, 0x00000014u, mode);
        ext_08306458(obj, 0x083123EFu, s + 1, mode);
        uint32_t t = ext_081cb184(obj, 0x083123EFu, s + 1, mode);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) =
            0x00000040u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) = (uint16_t)t;
        ext_0822b1f4(obj, 0x083123EFu, s + 1, mode);
        uint32_t u = ext_083064d4(*(volatile uint32_t *)(uintptr_t)a0,
                                  0x0830FEC3u, s + 1, mode);
        uint32_t s2 = ext_081cb184(0x08312868u, 0x0830FEC3u, s + 1, mode);
        uint32_t v = ext_08306434(u, 0x08312868u, s2, mode);
        if (v != 0) {
            uint32_t s3 = ext_081cb184(0x083127D3u, 0x08312868u, s2, mode);
            ext_08306458(obj, 0x083127D3u, s3 + 1, mode);
            uint32_t t3 = ext_081cb184(obj, 0x083127D3u, s3 + 1, mode);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) =
                (uint16_t)t3;
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) =
                0x00000080u;
            ext_0822b1f4(obj, 0x083127D3u, s3 + 1, 0x00000080u);
            tail_r3 = 0x00000080u;
        } else {
            uint32_t p1 = ext_083064d4(v, 0x083153CDu, s2, mode);
            uint32_t p2 = ext_083064d4(v, 0x083153CDu, s2, mode);
            uint32_t p3 = ext_083064d4(v, 0x083153CDu, s2, mode);
            uint32_t q = ext_081cb184(p2, 0x083153CDu, s2, mode);
            if (q > 0x00000013u) {
                tail_r3 = mode;
                goto tail;
            }
            uint32_t q2 = ext_081cb184(p3, 0x083153CDu, s2, mode);
            if (q2 > 0x00000013u) {
                tail_r3 = mode;
                goto tail;
            }
            uint32_t s3 = ext_081cb184(p2, 0x083153CDu, s2, mode);
            ext_08306458(f10, p2, s3 + 1, mode);
            uint32_t s4 = ext_081cb184(p3, 0x083153CDu, s2, mode);
            ext_08306458(f24, p3, s4 + 1, mode);
            uint32_t w1 = ext_08306788(f10, v, 0x00000010u, mode);
            uint32_t w2 = ext_08306788(f24, v, 0x00000010u, mode);
            uint32_t bb = *(volatile uint8_t *)(uintptr_t)p1 & 0x000000DFu;
            uint32_t mid_r2;
            if (bb == 0x00000057u) {
                *(volatile uint32_t *)(uintptr_t)w1 = w2;
                ext_08308fc0(0x00000001u, v, 0x00000010u, bb);
                *(volatile uint32_t *)(_frame + 944) = w2;
                *(volatile uint32_t *)(_frame + 948) =
                    *(volatile uint32_t *)(uintptr_t)w1;
                ext_083062e0(obj, 0x00000400u, 0x08312876u, w1);
                mid_r2 = 0x08312876u;
            } else {
                *(volatile uint32_t *)(_frame + 944) =
                    *(volatile uint32_t *)(uintptr_t)w1;
                ext_083062e0(obj, 0x00000400u, 0x083128ACu, w1);
                mid_r2 = 0x083128ACu;
            }
            uint32_t tm = ext_081cb184(obj, 0x00000400u, mid_r2, w1);
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) =
                (uint16_t)tm;
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) =
                0x00000010u;
            ext_0822b1f4(obj, 0x00000400u, mid_r2, 0x00000010u);
            tail_r3 = 0x00000010u;
        }
    } else {
        uint32_t s = ext_081cb184(0x083127D3u, 0u, 0x00000014u, mode);
        ext_08306458(obj, 0x083127D3u, s + 1, mode);
        uint32_t t = ext_081cb184(obj, 0x083127D3u, s + 1, mode);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) = (uint16_t)t;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) =
            0x00000080u;
        ext_0822b1f4(obj, 0x083127D3u, s + 1, 0x00000080u);
        tail_r3 = 0x00000080u;
    }
tail:
    ext_083062e0(obj, 0x00000400u, 0x083127E9u, tail_r3);
    uint32_t tt = ext_081cb184(obj, 0x00000400u, 0x083127E9u, tail_r3);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) = (uint16_t)tt;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) = 0x00000010u;
    ext_0822b1f4(obj, 0x00000400u, 0x083127E9u, 0x00000010u);
    ext_0822adda(obj, 0x00000400u, 0x083127E9u, 0x00000010u);
    return 0;
}
