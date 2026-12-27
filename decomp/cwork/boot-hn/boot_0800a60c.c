/*
 * boot_0800a60c — boot region, flash 0x0800a60c, 56 bytes.
 * HAND-WRITTEN candidate (Task HN): identity check on the
 * device block at 0xA2050000. Returns 1 only when the +0x28
 * word equals 0x0F1FAA4E and the +0x38 word equals
 * 0x0F1FAA4C; the 0x0DE517AB value at +0x28 with +0x38 ==
 * value-2 short-circuits to 0, as does every other mismatch
 * (the original's adcs sequence reduces to the == test
 * transcribed here). Tranche 1 failed this only on the
 * original's exit r2 (the last materialised constant) under
 * the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_0800a60c"), used))
uint32_t boot_0800a60c(void)
{
    const volatile uint32_t *s = (const uint32_t *)0xA2050000u;
    uint32_t v28 = s[0x28 / 4];
    uint32_t v38 = s[0x38 / 4];
    if (v28 == 0x0DE517ABu) {
        if (v38 == 0x0DE517ABu - 2)
            return 0;
    }
    if (v28 != 0x0F1FAA4Eu)
        return 0;
    return (v38 - 0x0F1FAA4Cu) == 0 ? 1 : 0;
}
