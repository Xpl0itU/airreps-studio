/*
 * app_fn_083639ac -- S865 stock function at 0x083639AC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_083639ac__083639ac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e884(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836366c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08363690(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083637c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083637f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836382c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083638dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083639ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083639ac;
L083639ac:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L083639c2;
L083639b6:
    r1 = 0x08331676u;
    r0 = 0x0832E881u;
    r2 = 0x01E1u;
    r0 = ext_08366848(r0, r1, r2, r3);
L083639c2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r6 = 0x04025B98u;
    r1 = 0x14208ADCu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r2 = 0x142423F5u;
    r5 = 0xB0010000u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r7;
    r0 = ext_0835e884(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_0834aa88(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1388));
    r2 = (r2 & ~0x000003FFu) | ((r1 << 0) & 0x000003FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1388)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1372));
    r2 = (r2 & ~0x00000300u) | ((r1 << 8) & 0x00000300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_0836366c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_083637c4(r0, r1, r2, r3);
    r0 = ext_0836382c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1412));
    r2 = (r2 & ~0x000003FFu) | ((r1 << 0) & 0x000003FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1412)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1392));
    r2 = (r2 & ~0x00000300u) | ((r1 << 8) & 0x00000300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1392)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08363690(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_083637f8(r0, r1, r2, r3);
    r0 = ext_083638dc(r0, r1, r2, r3);
    r2 = 0x100Fu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r1;
    r2 = 0x1093u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2312));
    r2 = (r2 & ~0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2312)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2312));
    r2 = (r2 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2312)) = (uint32_t)r2;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1336));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1352));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1356));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1360));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1304));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1320));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1324));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1328));
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = r2 & 0xFFFFu;
    r1 = (r1 >> 0) & 0x001FFFFFu;
    r0 = r0 & 0xFFFFu;
    r5 = (r5 >> 0) & 0x001FFFFFu;
    *(volatile uint32_t *)((_frame + 972)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 956)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 964)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r9;
    *(volatile uint32_t *)((_frame + 948)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = lr_;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = 0x100Eu;
    r1 = 0x060D287Au;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r0 = r7;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    /* OZ P1-L4 fix (ASM-AUDIT-P1K3 §4): the post-call
     * frame reloads are volatile (P1-H form), so the
     * frame stays live across the final call and GCC
     * cannot sibling-call it; stock's final exit is
     * bl 0x08366168 + add sp + pop {.., pc}, and the
     * compiled blob sibcalled it (SP restored + b.w). */
    r4 = *(volatile uint32_t *)(_frame + 996);
    r5 = *(volatile uint32_t *)(_frame + 1000);
    r6 = *(volatile uint32_t *)(_frame + 1004);
    r7 = *(volatile uint32_t *)(_frame + 1008);
    r8 = *(volatile uint32_t *)(_frame + 1012);
    r9 = *(volatile uint32_t *)(_frame + 1016);
    return r0;
}
