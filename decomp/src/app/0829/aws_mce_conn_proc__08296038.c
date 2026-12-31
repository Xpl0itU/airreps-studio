/*
 * aws_mce_conn_proc__08296038 -- S865 stock function at 0x08296038 (ledger extent 294 bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dw.py, 2026-12-15): span 294; standard seeded differential PASS (128 seeded cases); generic directed corpora 148/96 compared, zero failures; bespoke corpus 8 cases zero failures (the g8 compare matrix (the compare at 0x0829612a is against exactly 0x40): g8=0x10 reaches 0x0829611e; g8=0x40 with halfword 0xA000 and the finder modelled 1 reaches 0x0829612e/0x08296136/0x0829613c/0x08296142; the create-returns-0 case reaches 0x082960dc); block coverage 30/30.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082751e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827522c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295ff8(uint32_t, uint32_t, uint32_t, uint32_t);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */
uint32_t aws_mce_conn_proc__08296038(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08296038;
L08296038:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1424193Cu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = r0;
    r7 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082960f6;
L08296054:
    r2 = r0;
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 972)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = 0x060312C9u;
    r4 = r0;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    pb_log_teardown(0u, 0u, 7u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NO_SPECIFIC, role PB_ROLE_UNKNOWN — evidence in decomp/cwork/pb/b2/NOTES-B2.md site 7 */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = (r3 & ~0x00003000u);
    { int64_t _d = (int64_t)(r2) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00008000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08296086;
L08296080:
    { int64_t _d = (int64_t)(r3) - (0x0000C000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000C000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296150;
L08296086:
    if (r7 == 0) goto L082960d2;
L08296088:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829608a:
    r3 = r5 + 0x00000023u;
    r0 = 0x50000001u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r8 = 0x00000000u;
L0829609a:
    if (r4 == 0) goto L082960a2;
L0829609c:
    r1 = r7;
    r0 = ext_081fd558(r0, r1, r2, r3);
L082960a2:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082960f6;
L082960a8:
    if (r4 == 0) goto L082960f6;
L082960aa:
    r0 = r4;
    r0 = ext_08295ff8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r4;
    if (r0 == 0) goto L082960be;
L082960b8:
    r0 = ext_0826be5c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r4;
L082960be:
    r0 = r5;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L082960f6;
L082960c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082960f6;
L082960cc:
    r0 = ext_082954b4(r0, r1, r2, r3);
    goto L082960f6;
L082960d2:
    if (r4 != 0) goto L08296108;
L082960d4:
    r0 = ext_082953b0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082960fc;
L082960dc:
    r2 = r0;
    r1 = 0x0603127Au;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r2 = 0x060E320Du;
    r3 = 0x02C9u;
    r1 = r2 + 0x0000005Eu;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082960f6:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082960fc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    r1 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1424193Cu;
    r0 = ext_08281ea4(r0, r1, r2, r3);
L08296108:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L08296118;
L08296110:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = (r3 & 0x00000010u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829612a;
L08296118:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829608a;
L0829611e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082751e4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    goto L0829608a;
L0829612a:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829608a;
L0829612e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00008000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08296118;
L08296136:
    { int64_t _d = (int64_t)(r3) - (0x0000A000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000A000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08296088;
L0829613c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296088;
L08296142:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0827522c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r8;
    r4 = r8;
    goto L0829608a;
L08296150:
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r7;
    r0 = 0x50000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r8 = 0x00000001u;
    goto L0829609a;
    return r0;
}
