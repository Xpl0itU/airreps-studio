/*
 * app_fn_082477d8 -- S865 stock function at 0x082477D8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082477d8__082477d8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823dd00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824069c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082406d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082477d6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248e6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249b80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082517da(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082519d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825250c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825252c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082525ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253128(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825397c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253b68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255b74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255c0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256488(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082477d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082477d8;
L082477d8:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08253b68(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082519d8(r0, r1, r2, r3);
    r0 = ext_08251dc0(r0, r1, r2, r3);
    r0 = ext_0825250c(r0, r1, r2, r3);
    r0 = ext_0825252c(r0, r1, r2, r3);
    r0 = ext_08253128(r0, r1, r2, r3);
    r0 = ext_08255c0c(r0, r1, r2, r3);
    r0 = ext_082525ac(r0, r1, r2, r3);
    r0 = ext_082517da(r0, r1, r2, r3);
    r0 = ext_0825397c(r0, r1, r2, r3);
    r0 = ext_08249b80(r0, r1, r2, r3);
    r0 = ext_08248e6c(r0, r1, r2, r3);
    r0 = 0x08247C69u;
    r0 = ext_0824069c(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x082517C9u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x082498E5u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r0 = ext_0823dd00(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08253F29u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824B6F1u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08247B2Du;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0825104Du;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824F08Du;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08248FDDu;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824EC75u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824FF05u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r1 = 0x0824C12Du;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824DAC5u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08258B9Du;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x0824E6BDu;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08258D65u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08258EF1u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r3 = r4;
    r2 = r4;
    r1 = 0x08260DD5u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r1 = 0x082607EDu;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r3 = r4;
    r2 = r4;
    r0 = r4;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r0 = ext_082477d6(r0, r1, r2, r3);
    r0 = ext_082536f8(r0, r1, r2, r3);
    r0 = ext_08255b74(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08256488(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
