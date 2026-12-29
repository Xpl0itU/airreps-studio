/*
 * app_fn_0828e460 -- S865 stock function at 0x0828E460.
 *
 * C conversion (Task NC1-A, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task NC1-A run, 2026-12-29):
 * 109 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 12/12 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes).
 * Joint steering drew 6 case(s); steering drew 0 case(s).
 * Candidate: cwork/fp-band1/sim/fn_0828e460__0828e460.c (gen_band sim backend),
 * build gcc13@-Os; source of record
 * for the proof is cwork/cwork/fp-band1/sim/fn_0828e460__0828e460.c.
 */
/*
 * fn_0828e460 — S865 CM4 image, flash 0x0828E460, 86 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0828e460  push {r4, lr}
 *   0x0828e462  movs r1, #0x19
 *   0x0828e464  bl #0x827a440
 *   0x0828e468  mov r4, r0
 *   0x0828e46a  cbnz r0, #0x828e47a
 *   0x0828e46c  mov r2, r0
 *   0x0828e46e  ldr r1, [pc, #0x48]
 *   0x0828e470  ldr r0, [pc, #0x48]
 *   0x0828e472  bl #0x81fc33c
 *   0x0828e476  mov r0, r4
 *   0x0828e478  pop {r4, pc}
 *   0x0828e47a  bl #0x828f28c
 *   0x0828e47e  ldrb.w r3, [r4, #0x28]
 *   0x0828e482  cmp r3, #1
 *   0x0828e484  bne #0x828e498
 *   0x0828e486  cbnz r0, #0x828e4b2
 *   0x0828e488  ldrb.w r3, [r4, #0x29]
 *   0x0828e48c  cmp r3, #3
 *   0x0828e48e  bne #0x828e49c
 *   0x0828e490  ldrb.w r3, [r4, #0x89]
 *   0x0828e494  cmp r3, #2
 *   0x0828e496  beq #0x828e478
 *   0x0828e498  ldr r0, [pc, #0x24]
 *   0x0828e49a  b #0x828e478
 *   0x0828e49c  cmp r3, #4
 *   0x0828e49e  beq #0x828e478
 *   0x0828e4a0  cmp r3, #1
 *   0x0828e4a2  bne #0x828e498
 *   0x0828e4a4  ldrsb.w r3, [r4, #0x40]
 *   0x0828e4a8  ldr r0, [pc, #0x14]
 *   0x0828e4aa  cmp r3, #0
 *   0x0828e4ac  it lt
 *   0x0828e4ae  movs r0, #0
 *   0x0828e4b0  b #0x828e478
 *   0x0828e4b2  ldr r0, [pc, #0x10]
 *   0x0828e4b4  b #0x828e478
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f28c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828e460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828e460;
L0828e460:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000019u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827a440(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828e47a;
L0828e46c:
    r2 = r0;
    r1 = 0x06035AA5u;
    r0 = 0x0830F7CEu;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = r4;
L0828e478:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828e47a:
    r0 = ext_0828f28c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828e498;
L0828e486:
    if (r0 != 0) goto L0828e4b2;
L0828e488:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828e49c;
L0828e490:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828e478;
L0828e498:
    r0 = 0x03FFFFF1u;
    goto L0828e478;
L0828e49c:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828e478;
L0828e4a0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828e498;
L0828e4a4:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 64)));
    r0 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = 0x00000000u;
    }
    goto L0828e478;
L0828e4b2:
    r0 = 0x03FFFFFAu;
    goto L0828e478;
    return r0;
}
