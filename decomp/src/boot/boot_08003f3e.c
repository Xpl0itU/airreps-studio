/*
 * boot_08003f3e — boot-region function at 0x08003f3e, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08003f3e"), used))
int32_t boot_08003f3e(uint32_t arg)
{
    uint32_t st;
    if (arg == 2u) {
        st = *(volatile uint32_t *)(0xA21E0000u + 0xc);
        if ((int32_t)(st << 0x17) < 0)
            return -3;
        if ((int32_t)(st << 0xf) < 0)
            return -2;
        return st == 1u ? 0 : -4;
    }
    st = *(uint32_t *)(*(uint32_t *)(0x04005B6Cu + arg * 4u + 0x400u) + 0xc);
    if (st == 1u)
        return 0;
    if ((int32_t)(st << 0x1e) < 0)
        return -3;
    return (st & 4u) ? -2 : -4;
}
