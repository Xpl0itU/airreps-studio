/*
 * app_fn_08209FBC -- S865 stock function at 0x08209FBC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's fourth path
 * computes its flag from a halfword read at 0x1423298A
 * (XOR 1, masked to one bit), and that arm also leaves the
 * load address in the register the next call receives as
 * its fourth argument (x3 below); the two tails differ
 * only in the message id and the returned constant. Proof
 * is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08209388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082096c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082096f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209c20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08209fbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0820c178(a0, a1, a2, a3);
    v = ext_081fa5c8(v, a1, a2, a3);
    if (v == 1u) {
        uint32_t r = ext_08309260(0x08338CA4u, 0x0606C9DFu, 0u, a3);
        ext_0820c17c(r, 0x0606C9DFu, 0u, a3);
        return v;
    }
    uint32_t bit = *(volatile uint16_t *)(uintptr_t)(0x142329ECu + 36u) & 1u;
    if (bit != 0) {
        uint32_t r = ext_08309260(0x08338CA4u, 0x0606CA38u, 0u, a3);
        ext_0820c17c(r, 0x0606CA38u, 0u, a3);
        return 2u;
    }
    uint32_t obj = 0x142329B8u;
    uint32_t t = ext_0820c180(obj, bit, 8u, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = 0x08209F6Du;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 2) = (uint8_t)a0;
    uint32_t t2 = ext_08209c20(t, bit, 8u, 0x08209F6Du);
    uint32_t flag;
    uint32_t x3 = 0x08209F6Du;
    if (t2 != 0) {
        flag = (*(volatile uint16_t *)(uintptr_t)0x1423298Au ^ 1u) & 1u;
        x3 = 0x1423298Au;
    } else {
        uint32_t t3 = ext_08209388(t2, bit, 8u, 0x08209F6Du);
        flag = t3;
        if (t3 != 0) {
            flag = (*(volatile uint16_t *)(uintptr_t)0x1423298Au ^ 1u) & 1u;
            x3 = 0x1423298Au;
        } else {
            ext_082096c0(t3, bit, 8u, 0x08209F6Du);
        }
    }
    ext_082096f4(a0, bit, 8u, x3);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 1);
    uint32_t last = 1u;
    if (b != 0) {
        *(volatile uint8_t *)(uintptr_t)obj = 1u;
        last = 0u;
    }
    if (flag != 0 && last != 0) {
        uint32_t r = ext_08309260(0x08338CA4u, 0x0606CA80u, 0u, last);
        ext_0820c17c(r, 0x0606CA80u, 0u, last);
        return 0u;
    }
    uint32_t h = *(volatile uint16_t *)(uintptr_t)(0x142329ECu + 36u);
    uint32_t hv = h | 1u;
    *(volatile uint16_t *)(uintptr_t)(0x142329ECu + 36u) = (uint16_t)hv;
    uint32_t r = ext_08309260(0x08338CA4u, 0x0606CAC7u, 0u, hv);
    ext_0820c17c(r, 0x0606CAC7u, 0u, hv);
    return 0xBu;
}
