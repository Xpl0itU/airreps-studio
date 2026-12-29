/*
 * app_fn_082190b4 -- S865 stock function at 0x082190B4.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HB);
 * 114 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 20/20 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 11 case(s); steering drew 0 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_082190b4__082190b4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082190b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082190b4;
L082190b4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r5 = r1;
    r4 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000015u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r6 = r3;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ~0x0000006Fu;
    r3 = ~0x00000073u;
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 983)) = (uint8_t)r1;
    r1 = ~0x0000000Fu;
    *(volatile uint8_t *)((_frame + 977)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 979)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 993)) = (uint8_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = 0xE440u;
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r6 != 0) goto L08219192;
L08219134:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08219174;
L08219138:
    if (r5 != 0) goto L08219166;
L0821913a:
    if (r4 == 0) goto L08219160;
L0821913c:
    r3 = *(volatile uint16_t *)((_frame + 979));
L08219140:
    r1 = 0x0607C45Fu;
    r6 = 0x000003E8u;
    r6 = r3 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r4;
    r0 = 0x08339484u;
    r3 = r7;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08219160:
    r3 = *(volatile uint16_t *)((_frame + 977));
    goto L08219140;
L08219166:
    if (r4 == 0) goto L0821916e;
L08219168:
    r3 = *(volatile uint16_t *)((_frame + 987));
    goto L08219140;
L0821916e:
    r3 = *(volatile uint16_t *)((_frame + 985));
    goto L08219140;
L08219174:
    if (r5 != 0) goto L08219184;
L08219176:
    if (r4 == 0) goto L0821917e;
L08219178:
    r3 = *(volatile uint16_t *)((_frame + 983));
    goto L08219140;
L0821917e:
    r3 = *(volatile uint16_t *)((_frame + 981));
    goto L08219140;
L08219184:
    if (r4 == 0) goto L0821918c;
L08219186:
    r3 = *(volatile uint16_t *)((_frame + 991));
    goto L08219140;
L0821918c:
    r3 = *(volatile uint16_t *)((_frame + 989));
    goto L08219140;
L08219192:
    if (r4 == 0) goto L0821919a;
L08219194:
    r3 = *(volatile uint16_t *)((_frame + 995));
    goto L08219140;
L0821919a:
    r3 = *(volatile uint16_t *)((_frame + 993));
    goto L08219140;
    return r0;
}
