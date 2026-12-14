/*
 * func_082745ac — S865 CM4 image, flash 0x082745AC, 456 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082745ac  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082745b0  mov sb, r3
 *   0x082745b2  sub.w r3, r0, #0x2000
 *   0x082745b6  subs r3, #0x35
 *   0x082745b8  sub sp, #0x14
 *   0x082745ba  mov r5, r0
 *   0x082745bc  mov r7, r1
 *   0x082745be  mov r4, r2
 *   0x082745c0  cmp r3, #0xd
 *   0x082745c2  bhi.w #0x8274764
 *   0x082745c6  tbb [pc, r3]
 *   0x082745d8  mov r1, r0
 *   0x082745da  movs r2, #0x19
 *   0x082745dc  mov r0, r7
 *   0x082745de  bl #0x8273bcc
 *   0x082745e2  cbz r0, #0x827461c
 *   0x082745e4  ldrb.w r3, [sb]
 *   0x082745e8  strb r3, [r0], #1
 *   0x082745ec  movs r2, #0x18
 *   0x082745ee  mov r1, r4
 *   0x082745f0  bl #0x8283798
 *   0x082745f4  b #0x827466e
 *   0x082745f6  mov r1, r0
 *   0x082745f8  movs r2, #7
 *   0x082745fa  mov r0, r7
 *   0x082745fc  bl #0x8273bcc
 *   0x08274600  cbz r0, #0x827461c
 *   0x08274602  ldrb.w r3, [sb]
 *   0x08274606  strb r3, [r0], #1
 *   0x0827460a  movs r2, #6
 *   0x0827460c  b #0x82745ee
 *   0x0827460e  mov r1, r0
 *   0x08274610  movs r2, #6
 *   0x08274612  mov r0, r7
 *   0x08274614  bl #0x8273bcc
 *   0x08274618  cmp r0, #0
 *   0x0827461a  bne #0x827460a
 *   0x0827461c  ldr r0, [pc, #0x154]
 *   0x0827461e  ldr r1, [pc, #0x158]
 *   0x08274620  mov r3, r5
 *   0x08274622  movs r2, #1
 *   0x08274624  bl #0x81fc310
 *   0x08274628  ldr r0, [pc, #0x150]
 *   0x0827462a  b #0x8274670
 *   0x0827462c  ldrb r3, [r4, #2]
 *   0x0827462e  and r3, r3, #5
 *   0x08274632  cmp r3, #5
 *   0x08274634  mov r1, r0
 *   0x08274636  ite ne
 *   0x08274638  movs r2, #8
 *   0x0827463a  movs r2, #0xd
 *   0x0827463c  mov r0, r7
 *   0x0827463e  bl #0x8273bcc
 *   0x08274642  mov r6, r0
 *   0x08274644  cmp r0, #0
 *   0x08274646  beq #0x827461c
 *   0x08274648  movs r2, #3
 *   0x0827464a  mov r1, r4
 *   0x0827464c  bl #0x8283798
 *   0x08274650  ldrb r3, [r4, #2]
 *   0x08274652  lsls r2, r3, #0x1f
 *   0x08274654  add.w r0, r6, #3
 *   0x08274658  bpl #0x8274668
 *   0x0827465a  ldr.w r1, [r4, #3]
 *   0x0827465e  movs r2, #5
 *   0x08274660  bl #0x8283798
 *   0x08274664  add.w r0, r6, #8
 *   0x08274668  ldrb r3, [r4, #2]
 *   0x0827466a  lsls r3, r3, #0x1d
 *   0x0827466c  bmi #0x8274676
 *   0x0827466e  movs r0, #0
 *   0x08274670  add sp, #0x14
 *   0x08274672  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08274676  ldr.w r1, [r4, #7]
 *   0x0827467a  movs r2, #5
 *   0x0827467c  b #0x82745f0
 *   0x0827467e  movw r3, #0x203f
 *   0x08274682  cmp r0, r3
 *   0x08274684  ldrh r1, [r4]
 *   0x08274686  bne #0x827471c
 *   0x08274688  movs r3, #0xfc
 *   0x0827468a  udiv r2, r1, r3
 *   0x0827468e  uxth r6, r2
 *   0x08274690  cmp r1, #0
 *   0x08274692  beq #0x8274718
 *   0x08274694  mls r3, r3, r2, r1
 *   0x08274698  subs r3, #0
 *   0x0827469a  it ne
 *   0x0827469c  movs r3, #1
 *   0x0827469e  add r6, r3
 *   0x082746a0  movs r3, #3
 *   0x082746a2  str r3, [sp, #4]
 *   0x082746a4  mov.w fp, #0xfc
 *   0x082746a8  mov.w r8, #0
 *   0x082746ac  uxtb.w r2, fp
 *   0x082746b0  mov r3, r8
 *   0x082746b2  str r2, [sp, #8]
 *   0x082746b4  cmp r3, r6
 *   0x082746b6  add.w sl, r3, #1
 *   0x082746ba  bhs #0x827466e
 *   0x082746bc  cmp sl, r6
 *   0x082746be  ldr r3, [sp, #8]
 *   0x082746c0  it eq
 *   0x082746c2  ldrb r3, [r4]
 *   0x082746c4  ldr r2, [sp, #4]
 *   0x082746c6  itt eq
 *   0x082746c8  sub.w r3, r3, r8
 *   0x082746cc  uxtb r3, r3
 *   0x082746ce  adds r2, r3, r2
 *   0x082746d0  mov r1, r5
 *   0x082746d2  mov r0, r7
 *   0x082746d4  str r3, [sp, #0xc]
 *   0x082746d6  bl #0x8273bcc
 *   0x082746da  mov r2, r0
 *   0x082746dc  cmp r0, #0
 *   0x082746de  beq #0x827461c
 *   0x082746e0  ldrb.w r1, [sb]
 *   0x082746e4  strb r1, [r0]
 *   0x082746e6  movw r3, #0x203f
 *   0x082746ea  cmp r5, r3
 *   0x082746ec  it ne
 *   0x082746ee  ldrb r1, [r4, #8]
 *   0x082746f0  ldr r3, [sp, #0xc]
 *   0x082746f2  ittet ne
 *   0x082746f4  strb r1, [r0, #2]
 *   0x082746f6  strb r3, [r0, #3]
 *   0x082746f8  strb r3, [r2, #2]
 *   0x082746fa  adds r0, #4
 *   0x082746fc  it eq
 *   0x082746fe  adds r0, r2, #3
 *   0x08274700  cmp r6, #1
 *   0x08274702  bne #0x8274740
 *   0x08274704  movs r1, #3
 *   0x08274706  strb r1, [r2, #1]
 *   0x08274708  cbz r3, #0x8274712
 *   0x0827470a  ldr r1, [r4, #4]
 *   0x0827470c  mov r2, r3
 *   0x0827470e  bl #0x8283798
 *   0x08274712  add r8, fp
 *   0x08274714  mov r3, sl
 *   0x08274716  b #0x82746b4
 *   0x08274718  movs r3, #1
 *   0x0827471a  b #0x827469e
 *   0x0827471c  movs r2, #0xfb
 *   0x0827471e  udiv r3, r1, r2
 *   0x08274722  uxth r6, r3
 *   0x08274724  cbz r1, #0x827473c
 *   0x08274726  mls r3, r2, r3, r1
 *   0x0827472a  subs r3, #0
 *   0x0827472c  it ne
 *   0x0827472e  movs r3, #1
 *   0x08274730  add r6, r3
 *   0x08274732  movs r3, #4
 *   0x08274734  str r3, [sp, #4]
 *   0x08274736  mov.w fp, #0xfb
 *   0x0827473a  b #0x82746a8
 *   0x0827473c  movs r3, #1
 *   0x0827473e  b #0x8274730
 *   0x08274740  cmp.w sl, #1
 *   0x08274744  bne #0x827474c
 *   0x08274746  strb.w sl, [r2, #1]
 *   0x0827474a  b #0x827470a
 *   0x0827474c  cmp sl, r6
 *   0x0827474e  bne #0x827475c
 *   0x08274750  movs r1, #2
 *   0x08274752  strb r1, [r2, #1]
 *   0x08274754  ldr r1, [r4, #4]
 *   0x08274756  mov r2, r3
 *   0x08274758  add r1, r8
 *   0x0827475a  b #0x827470e
 *   0x0827475c  bhs #0x8274712
 *   0x0827475e  mov.w r1, #0
 *   0x08274762  b #0x8274752
 *   0x08274764  mov r3, r0
 *   0x08274766  ldr r1, [pc, #0x18]
 *   0x08274768  ldr r0, [pc, #8]
 *   0x0827476a  movs r2, #1
 *   0x0827476c  bl #0x81fc310
 *   0x08274770  ldr r0, [pc, #0x10]
 *   0x08274772  b #0x8274670
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273bcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082745ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082745ac;
L082745ac:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r3;
    r3 = r0 - 0x00002000u;
    { int64_t _d = (int64_t)(r3) - (0x00000035u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000035u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = r0;
    r7 = r1;
    r4 = r2;
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08274764;
L082745c6:
    switch (r3) {
    case 0: goto L082745f6;
    case 1: goto L082745d8;
    case 2: goto L0827467e;
    case 3: goto L0827467e;
    case 4: goto L08274764;
    case 5: goto L08274764;
    case 6: goto L08274764;
    case 7: goto L08274764;
    case 8: goto L08274764;
    case 9: goto L082745f6;
    case 10: goto L0827467e;
    case 11: goto L08274764;
    case 12: goto L0827462c;
    case 13: goto L0827460e;
    default: return r0; }
L082745d8:
    r1 = r0;
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08273bcc(r0, r1, r2, r3);
    if (r0 == 0) goto L0827461c;
L082745e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082745ee:
    r1 = r4;
L082745f0:
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L0827466e;
L082745f6:
    r1 = r0;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08273bcc(r0, r1, r2, r3);
    if (r0 == 0) goto L0827461c;
L08274602:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
L0827460a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082745ee;
L0827460e:
    r1 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08273bcc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827460a;
L0827461c:
    r0 = 0x0830F803u;
    r1 = 0x06048895u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L08274670;
L0827462c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = (r3 & 0x00000005u);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r2 = 0x00000008u;
        _res = r2;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (_itfZ) {
        r2 = 0x0000000Du;
        _res = r2;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r0 = r7;
    r0 = ext_08273bcc(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827461c;
L08274648:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r6 + 0x00000003u;
    if (!fN) goto L08274668;
L0827465a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = r6 + 0x00000008u;
L08274668:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08274676;
L0827466e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08274670:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274676:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082745f0;
L0827467e:
    r3 = 0x203Fu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    if (!fZ) goto L0827471c;
L08274688:
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 ? (r1 / r3) : 0;
    r6 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274718;
L08274694:
    r3 = r1 - r3 * r2;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000001u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
L0827469e:
    r6 = r6 + r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r11 = 0x000000FCu;
L082746a8:
    r8 = 0x00000000u;
    r2 = r11 & 0xFFu;
    r3 = r8;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
L082746b4:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r3 + 0x00000001u;
    if (fC) goto L0827466e;
L082746bc:
    { int64_t _d = (int64_t)(r10) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r6)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 976));
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    }
    r2 = *(volatile uint32_t *)((_frame + 972));
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = r3 - r8;
    }
    if (_itfZ) {
        r3 = r3 & 0xFFu;
    }
    { uint64_t _s = (uint64_t)(r3) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r5;
    r0 = r7;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08273bcc(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827461c;
L082746e0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r1;
    r3 = 0x203Fu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    }
    r3 = *(volatile uint32_t *)((_frame + 980));
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r1;
    }
    if (!_itfZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    }
    if (_itfZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r3;
    }
    if (!_itfZ) {
        { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r0 = _res;
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        { uint64_t _s = (uint64_t)(r2) + (0x00000003u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r2) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r0 = _res;
    }
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274740;
L08274704:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    if (r3 == 0) goto L08274712;
L0827470a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = r3;
L0827470e:
    r0 = ext_08283798(r0, r1, r2, r3);
L08274712:
    r8 = r8 + r11;
    r3 = r10;
    goto L082746b4;
L08274718:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827469e;
L0827471c:
    r2 = 0x000000FBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 ? (r1 / r2) : 0;
    r6 = r3 & 0xFFFFu;
    if (r1 == 0) goto L0827473c;
L08274726:
    r3 = r1 - r2 * r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000001u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
L08274730:
    r6 = r6 + r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r11 = 0x000000FBu;
    goto L082746a8;
L0827473c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08274730;
L08274740:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827474c;
L08274746:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r10;
    goto L0827470a;
L0827474c:
    { int64_t _d = (int64_t)(r10) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r6)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827475c;
L08274750:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08274752:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = r3;
    r1 = r1 + r8;
    goto L0827470e;
L0827475c:
    if (fC) goto L08274712;
L0827475e:
    r1 = 0x00000000u;
    goto L08274752;
L08274764:
    r3 = r0;
    r1 = 0x060488EEu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08274670;
    return r0;
}
