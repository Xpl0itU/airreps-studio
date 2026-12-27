/*
 * boot_080068e0 — boot region, flash 0x080068E0, entry of shared-body
 * unit span [0x080068E0, 0x08006BA8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080068e0  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x080068e4  ldr r5, [sp, #0x20]
 *   0x080068e6  mov r4, r0
 *   0x080068e8  mov ip, r1
 *   0x080068ea  cmp r3, #0
 *   0x080068ec  bne.w #0x80069f6
 *   0x080068f0  cmp r2, r1
 *   0x080068f2  mov r7, r2
 *   0x080068f4  bls #0x8006986
 *   0x080068f6  clz r2, r2
 *   0x080068fa  cbz r2, #0x800690e
 *   0x080068fc  rsb.w r0, r2, #0x20
 *   0x08006900  lsr.w r0, r4, r0
 *   0x08006904  lsls r1, r2
 *   0x08006906  lsls r7, r2
 *   0x08006908  orr.w ip, r0, r1
 *   0x0800690c  lsls r4, r2
 *   0x0800690e  lsr.w r8, r7, #0x10
 *   0x08006912  lsrs r3, r4, #0x10
 *   0x08006914  udiv r6, ip, r8
 *   0x08006918  uxth.w lr, r7
 *   0x0800691c  mls r1, r8, r6, ip
 *   0x08006920  orr.w r3, r3, r1, lsl #16
 *   0x08006924  mul r1, r6, lr
 *   0x08006928  cmp r1, r3
 *   0x0800692a  bls #0x8006940
 *   0x0800692c  adds r3, r7, r3
 *   0x0800692e  add.w r0, r6, #-1
 *   0x08006932  bhs.w #0x8006b68
 *   0x08006936  cmp r1, r3
 *   0x08006938  bls.w #0x8006b68
 *   0x0800693c  subs r6, #2
 *   0x0800693e  add r3, r7
 *   0x08006940  subs r3, r3, r1
 *   0x08006942  uxth r4, r4
 *   0x08006944  udiv r0, r3, r8
 *   0x08006948  mls r3, r8, r0, r3
 *   0x0800694c  orr.w r4, r4, r3, lsl #16
 *   0x08006950  mul lr, r0, lr
 *   0x08006954  cmp lr, r4
 *   0x08006956  bls #0x800696c
 *   0x08006958  adds r4, r7, r4
 *   0x0800695a  add.w r3, r0, #-1
 *   0x0800695e  bhs.w #0x8006b6c
 *   0x08006962  cmp lr, r4
 *   0x08006964  bls.w #0x8006b6c
 *   0x08006968  subs r0, #2
 *   0x0800696a  add r4, r7
 *   0x0800696c  orr.w r0, r0, r6, lsl #16
 *   0x08006970  sub.w r4, r4, lr
 *   0x08006974  movs r6, #0
 *   0x08006976  cbz r5, #0x8006980
 *   0x08006978  lsrs r4, r2
 *   0x0800697a  movs r3, #0
 *   0x0800697c  strd r4, r3, [r5]
 *   0x08006980  mov r1, r6
 *   0x08006982  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08006986  cbnz r2, #0x800698a
 *   0x08006988  udf #0xff
 *   0x0800698a  clz r2, r2
 *   0x0800698e  cmp r2, #0
 *   0x08006990  bne #0x8006a34
 *   0x08006992  subs r3, r1, r7
 *   0x08006994  lsr.w lr, r7, #0x10
 *   0x08006998  uxth.w r8, r7
 *   0x0800699c  movs r6, #1
 *   0x0800699e  udiv ip, r3, lr
 *   0x080069a2  lsrs r1, r4, #0x10
 *   0x080069a4  mls r3, lr, ip, r3
 *   0x080069a8  orr.w r1, r1, r3, lsl #16
 *   0x080069ac  mul r3, r8, ip
 *   0x080069b0  cmp r3, r1
 *   0x080069b2  bls #0x80069c4
 *   0x080069b4  adds r1, r7, r1
 *   0x080069b6  add.w r0, ip, #-1
 *   0x080069ba  bhs #0x80069c2
 *   0x080069bc  cmp r3, r1
 *   0x080069be  bhi.w #0x8006b94
 *   0x080069c2  mov ip, r0
 *   0x080069c4  subs r1, r1, r3
 *   0x080069c6  uxth r3, r4
 *   0x080069c8  udiv r0, r1, lr
 *   0x080069cc  mls r1, lr, r0, r1
 *   0x080069d0  orr.w r4, r3, r1, lsl #16
 *   0x080069d4  mul r8, r8, r0
 *   0x080069d8  cmp r8, r4
 *   0x080069da  bls #0x80069ec
 *   0x080069dc  adds r4, r7, r4
 *   0x080069de  add.w r3, r0, #-1
 *   0x080069e2  bhs #0x80069ea
 *   0x080069e4  cmp r8, r4
 *   0x080069e6  bhi.w #0x8006b9c
 *   0x080069ea  mov r0, r3
 *   0x080069ec  sub.w r4, r4, r8
 *   0x080069f0  orr.w r0, r0, ip, lsl #16
 *   0x080069f4  b #0x8006976
 *   0x080069f6  cmp r3, r1
 *   0x080069f8  bls #0x8006a0e
 *   0x080069fa  cmp r5, #0
 *   0x080069fc  beq.w #0x8006b62
 *   0x08006a00  movs r6, #0
 *   0x08006a02  strd r0, r1, [r5]
 *   0x08006a06  mov r0, r6
 *   0x08006a08  mov r1, r6
 *   0x08006a0a  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08006a0e  clz r6, r3
 *   0x08006a12  cmp r6, #0
 *   0x08006a14  bne #0x8006aac
 *   0x08006a16  cmp r3, r1
 *   0x08006a18  blo #0x8006a20
 *   0x08006a1a  cmp r2, r0
 *   0x08006a1c  bhi.w #0x8006b90
 *   0x08006a20  subs r4, r0, r2
 *   0x08006a22  sbc.w r1, r1, r3
 *   0x08006a26  movs r0, #1
 *   0x08006a28  mov ip, r1
 *   0x08006a2a  cmp r5, #0
 *   0x08006a2c  beq #0x8006980
 *   0x08006a2e  strd r4, ip, [r5]
 *   0x08006a32  b #0x8006980
 *   0x08006a34  rsb.w r3, r2, #0x20
 *   0x08006a38  lsr.w r6, r0, r3
 *   0x08006a3c  lsls r7, r2
 *   0x08006a3e  lsl.w r0, r1, r2
 *   0x08006a42  lsr.w lr, r7, #0x10
 *   0x08006a46  lsrs r1, r3
 *   0x08006a48  orrs r0, r6
 *   0x08006a4a  lsrs r3, r0, #0x10
 *   0x08006a4c  udiv r6, r1, lr
 *   0x08006a50  uxth.w r8, r7
 *   0x08006a54  mls r1, lr, r6, r1
 *   0x08006a58  orr.w r3, r3, r1, lsl #16
 *   0x08006a5c  mul r1, r6, r8
 *   0x08006a60  cmp r1, r3
 *   0x08006a62  lsl.w r4, r4, r2
 *   0x08006a66  bls #0x8006a7c
 *   0x08006a68  adds r3, r7, r3
 *   0x08006a6a  add.w ip, r6, #-1
 *   0x08006a6e  bhs.w #0x8006b8c
 *   0x08006a72  cmp r1, r3
 *   0x08006a74  bls.w #0x8006b8c
 *   0x08006a78  subs r6, #2
 *   0x08006a7a  add r3, r7
 *   0x08006a7c  subs r3, r3, r1
 *   0x08006a7e  uxth r1, r0
 *   0x08006a80  udiv r0, r3, lr
 *   0x08006a84  mls r3, lr, r0, r3
 *   0x08006a88  orr.w r1, r1, r3, lsl #16
 *   0x08006a8c  mul r3, r0, r8
 *   0x08006a90  cmp r3, r1
 *   0x08006a92  bls #0x8006aa4
 *   0x08006a94  adds r1, r7, r1
 *   0x08006a96  add.w ip, r0, #-1
 *   0x08006a9a  bhs #0x8006b84
 *   0x08006a9c  cmp r3, r1
 *   0x08006a9e  bls #0x8006b84
 *   0x08006aa0  subs r0, #2
 *   0x08006aa2  add r1, r7
 *   0x08006aa4  subs r3, r1, r3
 *   0x08006aa6  orr.w r6, r0, r6, lsl #16
 *   0x08006aaa  b #0x800699e
 *   0x08006aac  rsb.w ip, r6, #0x20
 *   0x08006ab0  lsl.w r4, r3, r6
 *   0x08006ab4  lsr.w r3, r2, ip
 *   0x08006ab8  orrs r4, r3
 *   0x08006aba  lsr.w r7, r0, ip
 *   0x08006abe  lsl.w r3, r1, r6
 *   0x08006ac2  lsr.w lr, r4, #0x10
 *   0x08006ac6  lsr.w r1, r1, ip
 *   0x08006aca  orrs r7, r3
 *   0x08006acc  lsrs r3, r7, #0x10
 *   0x08006ace  udiv sb, r1, lr
 *   0x08006ad2  uxth.w r8, r4
 *   0x08006ad6  mls r1, lr, sb, r1
 *   0x08006ada  orr.w r1, r3, r1, lsl #16
 *   0x08006ade  mul sl, sb, r8
 *   0x08006ae2  cmp sl, r1
 *   0x08006ae4  lsl.w r2, r2, r6
 *   0x08006ae8  lsl.w r3, r0, r6
 *   0x08006aec  bls #0x8006b00
 *   0x08006aee  adds r1, r4, r1
 *   0x08006af0  add.w r0, sb, #-1
 *   0x08006af4  bhs #0x8006b88
 *   0x08006af6  cmp sl, r1
 *   0x08006af8  bls #0x8006b88
 *   0x08006afa  sub.w sb, sb, #2
 *   0x08006afe  add r1, r4
 *   0x08006b00  sub.w r1, r1, sl
 *   0x08006b04  uxth r7, r7
 *   0x08006b06  udiv r0, r1, lr
 *   0x08006b0a  mls r1, lr, r0, r1
 *   0x08006b0e  orr.w r7, r7, r1, lsl #16
 *   0x08006b12  mul r8, r0, r8
 *   0x08006b16  cmp r8, r7
 *   0x08006b18  bls #0x8006b2a
 *   0x08006b1a  adds r7, r4, r7
 *   0x08006b1c  add.w r1, r0, #-1
 *   0x08006b20  bhs #0x8006b80
 *   0x08006b22  cmp r8, r7
 *   0x08006b24  bls #0x8006b80
 *   0x08006b26  subs r0, #2
 *   0x08006b28  add r7, r4
 *   0x08006b2a  orr.w r0, r0, sb, lsl #16
 *   0x08006b2e  sub.w r7, r7, r8
 *   0x08006b32  umull r8, sb, r0, r2
 *   0x08006b36  cmp r7, sb
 *   0x08006b38  mov lr, r8
 *   0x08006b3a  mov r1, sb
 *   0x08006b3c  blo #0x8006b74
 *   0x08006b3e  beq #0x8006b70
 *   0x08006b40  cbz r5, #0x8006b5a
 *   0x08006b42  subs.w r2, r3, lr
 *   0x08006b46  sbc.w r7, r7, r1
 *   0x08006b4a  lsl.w ip, r7, ip
 *   0x08006b4e  lsrs r2, r6
 *   0x08006b50  orr.w r2, ip, r2
 *   0x08006b54  lsrs r7, r6
 *   0x08006b56  strd r2, r7, [r5]
 *   0x08006b5a  movs r6, #0
 *   0x08006b5c  mov r1, r6
 *   0x08006b5e  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08006b62  mov r6, r5
 *   0x08006b64  mov r0, r5
 *   0x08006b66  b #0x8006980
 *   0x08006b68  mov r6, r0
 *   0x08006b6a  b #0x8006940
 *   0x08006b6c  mov r0, r3
 *   0x08006b6e  b #0x800696c
 *   0x08006b70  cmp r3, r8
 *   0x08006b72  bhs #0x8006b40
 *   0x08006b74  subs.w lr, r8, r2
 *   0x08006b78  sbc.w r1, sb, r4
 *   0x08006b7c  subs r0, #1
 *   0x08006b7e  b #0x8006b40
 *   0x08006b80  mov r0, r1
 *   0x08006b82  b #0x8006b2a
 *   0x08006b84  mov r0, ip
 *   0x08006b86  b #0x8006aa4
 *   0x08006b88  mov sb, r0
 *   0x08006b8a  b #0x8006b00
 *   0x08006b8c  mov r6, ip
 *   0x08006b8e  b #0x8006a7c
 *   0x08006b90  mov r0, r6
 *   0x08006b92  b #0x8006a2a
 *   0x08006b94  sub.w ip, ip, #2
 *   0x08006b98  add r1, r7
 *   0x08006b9a  b #0x80069c4
 *   0x08006b9c  subs r0, #2
 *   0x08006b9e  add r4, r7
 *   0x08006ba0  b #0x80069ec
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>


static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_080068e0"), used))
uint32_t boot_080068e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080068e0;
L080068e0:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r4 = r0;
    r12 = r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080069f6;
L080068f0:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    if ((!fC || fZ)) goto L08006986;
L080068f6:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    if (r2 == 0) goto L0800690e;
L080068fc:
    r0 = 0x00000020u - r2;
    r0 = r4 >> (r0 & 0xFFu);
    r1 = sh_lsl(r1, r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (r0 | r1);
    r4 = sh_lsl(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L0800690e:
    r8 = r7 >> (0x00000010u & 0xFFu);
    r3 = sh_lsr(r4, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r8 ? (r12 / r8) : 0;
    lr_ = r7 & 0xFFFFu;
    r1 = r12 - r8 * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * lr_;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006940;
L0800692c:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r6 + 0xFFFFFFFFu;
    if (fC) goto L08006b68;
L08006936:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b68;
L0800693c:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L08006940:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r4 & 0xFFFFu;
    r0 = r8 ? (r3 / r8) : 0;
    r3 = r3 - r8 * r0;
    r4 = (r4 | sh_lsl(r3, 16u));
    lr_ = r0 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800696c;
L08006958:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b6c;
L08006962:
    { int64_t _d = (int64_t)(lr_) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r4)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b6c;
L08006968:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
L0800696c:
    r0 = (r0 | sh_lsl(r6, 16u));
    r4 = r4 - lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08006976:
    if (r5 == 0) goto L08006980;
L08006978:
    r4 = sh_lsr(r4, r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r3;
L08006980:
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006986:
    if (r2 != 0) goto L0800698a;
L08006988:
    for (;;) { } /* udf: faults, never returns */
L0800698a:
    r2 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006a34;
L08006992:
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r8 = r7 & 0xFFFFu;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800699e:
    r12 = lr_ ? (r3 / lr_) : 0;
    r1 = sh_lsr(r4, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 - lr_ * r12;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r8 * r12;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080069c4;
L080069b4:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r12 + 0xFFFFFFFFu;
    if (fC) goto L080069c2;
L080069bc:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b94;
L080069c2:
    r12 = r0;
L080069c4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r4 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r4 = (r3 | sh_lsl(r1, 16u));
    r8 = r8 * r0;
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080069ec;
L080069dc:
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r0 + 0xFFFFFFFFu;
    if (fC) goto L080069ea;
L080069e4:
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b9c;
L080069ea:
    r0 = r3;
L080069ec:
    r4 = r4 - r8;
    r0 = (r0 | sh_lsl(r12, 16u));
    goto L08006976;
L080069f6:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006a0e;
L080069fa:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006b62;
L08006a00:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r1;
    r0 = r6;
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006a0e:
    r6 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006aac;
L08006a16:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006a20;
L08006a1a:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006b90;
L08006a20:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r1) - (r3) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r1;
L08006a2a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006980;
L08006a2e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r12;
    goto L08006980;
L08006a34:
    r3 = 0x00000020u - r2;
    r6 = r0 >> (r3 & 0xFFu);
    r7 = sh_lsl(r7, r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r1 << (r2 & 0xFFu);
    lr_ = r7 >> (0x00000010u & 0xFFu);
    r1 = sh_lsr(r1, r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r0 | r6);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r0, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = lr_ ? (r1 / lr_) : 0;
    r8 = r7 & 0xFFFFu;
    r1 = r1 - lr_ * r6;
    r3 = (r3 | sh_lsl(r1, 16u));
    r1 = r6 * r8;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 << (r2 & 0xFFu);
    if ((!fC || fZ)) goto L08006a7c;
L08006a68:
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r12 = r6 + 0xFFFFFFFFu;
    if (fC) goto L08006b8c;
L08006a72:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b8c;
L08006a78:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r7;
L08006a7c:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r0 & 0xFFFFu;
    r0 = lr_ ? (r3 / lr_) : 0;
    r3 = r3 - lr_ * r0;
    r1 = (r1 | sh_lsl(r3, 16u));
    r3 = r0 * r8;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006aa4;
L08006a94:
    { uint64_t _s = (uint64_t)(r7) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r12 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b84;
L08006a9c:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b84;
L08006aa0:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 + r7;
L08006aa4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = (r0 | sh_lsl(r6, 16u));
    goto L0800699e;
L08006aac:
    r12 = 0x00000020u - r6;
    r4 = r3 << (r6 & 0xFFu);
    r3 = r2 >> (r12 & 0xFFu);
    r4 = (r4 | r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0 >> (r12 & 0xFFu);
    r3 = r1 << (r6 & 0xFFu);
    lr_ = r4 >> (0x00000010u & 0xFFu);
    r1 = r1 >> (r12 & 0xFFu);
    r7 = (r7 | r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r7, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = lr_ ? (r1 / lr_) : 0;
    r8 = r4 & 0xFFFFu;
    r1 = r1 - lr_ * r9;
    r1 = (r3 | sh_lsl(r1, 16u));
    r10 = r9 * r8;
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 << (r6 & 0xFFu);
    r3 = r0 << (r6 & 0xFFu);
    if ((!fC || fZ)) goto L08006b00;
L08006aee:
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r9 + 0xFFFFFFFFu;
    if (fC) goto L08006b88;
L08006af6:
    { int64_t _d = (int64_t)(r10) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r1)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b88;
L08006afa:
    r9 = r9 - 0x00000002u;
    r1 = r1 + r4;
L08006b00:
    r1 = r1 - r10;
    r7 = r7 & 0xFFFFu;
    r0 = lr_ ? (r1 / lr_) : 0;
    r1 = r1 - lr_ * r0;
    r7 = (r7 | sh_lsl(r1, 16u));
    r8 = r0 * r8;
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b2a;
L08006b1a:
    { uint64_t _s = (uint64_t)(r4) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r0 + 0xFFFFFFFFu;
    if (fC) goto L08006b80;
L08006b22:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08006b80;
L08006b26:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r7 = r7 + r4;
L08006b2a:
    r0 = (r0 | sh_lsl(r9, 16u));
    r7 = r7 - r8;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r8 = (uint32_t)_p; r9 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r7) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r9)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r8;
    r1 = r9;
    if (!fC) goto L08006b74;
L08006b3e:
    if (fZ) goto L08006b70;
L08006b40:
    if (r5 == 0) goto L08006b5a;
L08006b42:
    { int64_t _d = (int64_t)(r3) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (lr_)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r7) - (r1) - (1 - fC);
      _res = (uint32_t)_d; }
    r7 = _res;
    r12 = r7 << (r12 & 0xFFu);
    r2 = sh_lsr(r2, r6);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r12 | r2);
    r7 = sh_lsr(r7, r6);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5)) + 4) = r7;
L08006b5a:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006b62:
    r6 = r5;
    r0 = r5;
    goto L08006980;
L08006b68:
    r6 = r0;
    goto L08006940;
L08006b6c:
    r0 = r3;
    goto L0800696c;
L08006b70:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08006b40;
L08006b74:
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r9) - (r4) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08006b40;
L08006b80:
    r0 = r1;
    goto L08006b2a;
L08006b84:
    r0 = r12;
    goto L08006aa4;
L08006b88:
    r9 = r0;
    goto L08006b00;
L08006b8c:
    r6 = r12;
    goto L08006a7c;
L08006b90:
    r0 = r6;
    goto L08006a2a;
L08006b94:
    r12 = r12 - 0x00000002u;
    r1 = r1 + r7;
    goto L080069c4;
L08006b9c:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = r4 + r7;
    goto L080069ec;
    return r0;
}
