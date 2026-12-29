/*
 * app_fn_08257B20 -- S865 stock function at 0x08257b20.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: a record is built inside
 * the frame at frame + 952 and its addresses are passed
 * to five callees. All stores are transcribed in the
 * render's order, including the word store at
 * frame + 960 whose low byte is overwritten later.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c97c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257594(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257794(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08257b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 952);
    *(volatile uint32_t *)(_frame + 960) = 0u;
    uint32_t t0 = ext_082665c0(rec + 0x0000000Cu, 0u, 0x0000000Du, a3);
    *(volatile uint8_t *)(_frame + 980) = (uint8_t)0x00000050u;
    *(volatile uint32_t *)(_frame + 984) = 0x000000C8u;
    *(volatile uint32_t *)(_frame + 988) = 0x00000011u;
    *(volatile uint8_t *)(_frame + 960) = (uint8_t)1u;
    ext_08257794(t0, 0u, 0x000000C8u, 0x00000011u);
    ext_0820e03c(rec + 0x00000009u, 0u, 0x00030D40u, 0x00000011u);
    *(volatile uint32_t *)(_frame + 996) = rec + 0x00000008u;
    *(volatile uint32_t *)(_frame + 956) =
        *(volatile uint16_t *)(_frame + 965);
    *(volatile uint32_t *)(_frame + 952) =
        *(volatile uint32_t *)(_frame + 961);
    *(volatile uint32_t *)(_frame + 969) = a0;
    *(volatile uint8_t *)(_frame + 973) = (uint8_t)a1;
    ext_08309260(0x08338F98u, 0x060B3E30u, 0x00000003u, a0);
    uint32_t u = ext_0820c97c(rec + 0x0000001Cu, 0x060B3E30u,
                              0x00000003u, a0);
    if (u == 0) {
        uint32_t w2 = ext_0820e158(rec + 0x00000009u, a2, 0x00000003u, a0);
        if (w2 == 0) {
            ext_08309260(0x08338F98u, 0x060B3ED2u, 0x00000001u, a2);
            return 0;
        }
        *(volatile uint32_t *)(uintptr_t)a2 = u;
        return u;
    }
    uint32_t t1 = ext_0830a300(0x08338F98u, 0x060B3E80u, 0x00000001u, u);
    *(volatile uint32_t *)(uintptr_t)a2 = 0u;
    if (u == 0x03FFFFFAu) {
        ext_08257594(t1, 0x060B3E80u, 0x00000001u, 0x03FFFFFAu);
        return 9;
    }
    return 1;
}
