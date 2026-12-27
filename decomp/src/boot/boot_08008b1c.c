/*
 * boot_08008b1c — shared-body unit, flash span [0x08008b1c, 0x08008b38).
 * Task HO: the fragment family is converted as ONE unit at the whole
 * parent extent; every entry below was proven as an entry by
 * bootregion_probe.py (per-entry cases, coverage over the
 * union body). See decomp/cwork/RESULTS-HO.md.
 */
#include <stdint.h>
#include <stddef.h>


__attribute__((section(".text.func_08008b1c"), used))
uint32_t boot_08008b1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08008b1c;
L08008b1c:
    r2 = r2 + r1;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 + 0xFFFFFFFFu;
    if (!fZ) goto L08008b28;
L08008b26:
    return r0;
L08008b28:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
L08008b2a:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r4;
    r3 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008b2a;
L08008b36:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
