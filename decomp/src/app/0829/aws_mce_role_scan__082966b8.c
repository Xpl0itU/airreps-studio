/*
 * aws_mce_role_scan__082966b8 - S865 CM4 image, flash 0x082966B8.
 *
 * Converted from assembly to C under the no-assembly rule
 * (maintainer, 2026-12-14): accepted on behavioural equivalence
 * on the differential runner, not byte identity.
 *
 * Proof (Task DN, 2026-12-15; runner
 * decomp/cwork/tools/verify_dn.py, results
 * decomp/cwork/adjudication-dn.json):
 * 128-case VMA differential PASS; directed corpus 4/4 PASS with the entry callee modelled (count 0 with the follow-up probe returning 0 / nonzero; count 1 with the -0x23 sentinel entry and with a plain entry, walking the 13-slot role table); block coverage 11/11.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296680(uint32_t, uint32_t, uint32_t, uint32_t);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */
uint32_t aws_mce_role_scan__082966b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082966b8;
L082966b8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r5 = r0;
    r8 = r1;
    r0 = r11;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082757a0(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
L082966d2:
    { int64_t _d = (int64_t)(r6) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r9)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082966fe;
L082966d6:
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    r3 = 0x14241950u;
    r1 = r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = r5;
    r0 = ext_08296680(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08296734;
L082966ea:
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r5 + 0x00000023u;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    goto L08296734;
L082966fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + (r6 << 2)));
    r3 = 0x0832E37Cu;
    r10 = r0 + 0x00000023u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829670a:
    { int64_t _d = (int64_t)(r7) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Du)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296712;
L0829670e:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082966d2;
L08296712:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r4 = r0;
    if (r0 == 0) goto L0829673c;
L08296724:
    r3 = r0;
    *(volatile uint32_t *)((_frame + 960)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    r1 = 0x06030FE2u;
    r0 = 0x0832E2E4u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    pb_log_teardown(0u, 0u, 5u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NO_SPECIFIC, role PB_ROLE_UNKNOWN — evidence in decomp/cwork/pb/b2/NOTES-B2.md site 5 */
L08296734:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829673c:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0829670a;
    return r0;
}
