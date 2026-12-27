/*
 * boot_08003fc4 — boot region, flash 0x08003fc4, 48 bytes.
 * HAND-WRITTEN candidate (Task HN): search over 8-byte
 * {first, second} table entries. The next entry's second word
 * == 0 terminates the walk (returns this entry's second);
 * otherwise the first entry whose successor's first exceeds
 * the key supplies the return value. Tranche 1 failed this
 * only on scratch-register allocation under the old strict
 * compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_08003fc4"), used))
uint32_t boot_08003fc4(uint32_t key, const uint32_t *t)
{
    key &= 0x07FFFFFFu;
    for (uint32_t i = 0;; i++) {
        if (t[2 * (i + 1) + 1] == 0)
            return t[2 * i + 1];
        if (t[2 * i] > key)
            continue;
        if (t[2 * (i + 1)] > key)
            return t[2 * i + 1];
    }
}
