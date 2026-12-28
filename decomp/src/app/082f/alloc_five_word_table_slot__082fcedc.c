/*
 * alloc_five_word_table_slot__082fcedc -- S865 stock function at 0x082FCEDC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render scans the
 * five-word table at 0x14247080 for a zero word: a nonzero
 * word advances the scan, a zero word is filled in (three
 * stores) and reported, and a full table is reported with
 * the second call and a -1 return. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f91f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9218(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t alloc_five_word_table_slot__082fcedc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t ret = ext_082f91f0(a0, a1, a2, a3);
    uint32_t base = 0x14247080u;
    uint32_t cur = base;
    for (uint32_t i = 0;; i++) {
        if (i == 5u) {
            ext_082f9218(ret, a1, base, i);
            return 0xFFFFFFFFu;
        }
        uint32_t w = *(volatile uint32_t *)(uintptr_t)cur;
        cur += 4u;
        if (w != 0)
            continue;
        *(volatile uint16_t *)(uintptr_t)(base + i * 2u + 20u)
            = (uint16_t)a1;
        *(volatile uint8_t *)(uintptr_t)(base + i + 30u) = (uint8_t)a2;
        *(volatile uint32_t *)(uintptr_t)(base + i * 4u) = a0;
        ext_082f9218(ret, base + i, base, i);
        return 0;
    }
}
