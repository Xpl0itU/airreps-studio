/*
 * fn_08352b2a — S865 CM4 image, flash 0x08352B2A, 804 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08352b2a  ldrh r3, [r0, #0x14]
 *   0x08352b2c  add r7, r3
 *   0x08352b2e  ldr r3, [pc, #0x1c4]
 *   0x08352b30  cmp r2, #0x27
 *   0x08352b32  bic r7, r7, #0xfc000000
 *   0x08352b36  str r7, [r3]
 *   0x08352b38  it ne
 *   0x08352b3a  adds r2, #1
 *   0x08352b3c  ldr r3, [pc, #0x1a0]
 *   0x08352b3e  ite ne
 *   0x08352b40  uxtb r1, r2
 *   0x08352b42  movs r1, #0
 *   0x08352b44  strb r1, [r3]
 *   0x08352b46  mov.w r8, #0
 *   0x08352b4a  ldrb.w r3, [sp, #0x43]
 *   0x08352b4e  uxtb.w r7, r8
 *   0x08352b52  cmp r3, r7
 *   0x08352b54  bls #0x8352bb4
 *   0x08352b56  ldr.w r2, [fp]
 *   0x08352b5a  ldrh r2, [r2, #0x18]
 *   0x08352b5c  cmp r2, #0xaa
 *   0x08352b5e  bne #0x8352c12
 *   0x08352b60  ldrb.w r1, [sb]
 *   0x08352b64  cmp r1, #0xaa
 *   0x08352b66  beq #0x8352c12
 *   0x08352b68  movs r2, #2
 *   0x08352b6a  mov r3, r4
 *   0x08352b6c  mov r0, r2
 *   0x08352b6e  ldr r1, [pc, #0x188]
 *   0x08352b70  str r7, [sp]
 *   0x08352b72  bl #0x8366168
 *   0x08352b76  ldr r2, [pc, #0x168]
 *   0x08352b78  ldrb r3, [r2]
 *   0x08352b7a  cbz r3, #0x8352bca
 *   0x08352b7c  subs r3, #1
 *   0x08352b7e  uxtb r3, r3
 *   0x08352b80  ldr r0, [pc, #0x178]
 *   0x08352b82  ldr.w r1, [fp]
 *   0x08352b86  ldrb.w r0, [r0, #0x154]
 *   0x08352b8a  cmp r0, #8
 *   0x08352b8c  ldr r0, [pc, #0x154]
 *   0x08352b8e  bne #0x8352bce
 *   0x08352b90  strb r3, [r2]
 *   0x08352b92  movs r2, #0x1b
 *   0x08352b94  mla r2, r2, r3, r0
 *   0x08352b98  movs r6, #0
 *   0x08352b9a  strb r6, [r2, #0x10]
 *   0x08352b9c  strb r6, [r2, #0x11]
 *   0x08352b9e  movs r2, #0x1b
 *   0x08352ba0  mla r3, r2, r3, r0
 *   0x08352ba4  ldrh r1, [r1, #0x14]
 *   0x08352ba6  ldr r3, [r3, #8]
 *   0x08352ba8  mla r7, r7, r1, r3
 *   0x08352bac  ldr r3, [pc, #0x144]
 *   0x08352bae  bic r7, r7, #0xfc000000
 *   0x08352bb2  str r7, [r3]
 *   0x08352bb4  ldr r3, [pc, #0x144]
 *   0x08352bb6  ldrb.w r1, [sp, #0x43]
 *   0x08352bba  ldrb.w r3, [r3, #0x154]
 *   0x08352bbe  ldr r7, [pc, #0x140]
 *   0x08352bc0  tst.w r3, #0x10
 *   0x08352bc4  beq #0x8352cb6
 *   0x08352bc6  strb r1, [r7]
 *   0x08352bc8  b #0x835246c
 *   0x08352bca  movs r3, #0x27
 *   0x08352bcc  b #0x8352b80
 *   0x08352bce  add.w r2, r3, r3, lsl #1
 *   0x08352bd2  add.w r2, r2, r2, lsl #3
 *   0x08352bd6  add r2, r0
 *   0x08352bd8  ldrh.w ip, [r2, #0x14]
 *   0x08352bdc  movs r2, #0x1b
 *   0x08352bde  mla r2, r2, r3, r0
 *   0x08352be2  adds r2, #0x10
 *   0x08352be4  strb r7, [r2, #9]
 *   0x08352be6  cbnz r7, #0x8352bfe
 *   0x08352be8  mvn ip, #1
 *   0x08352bec  mov.w r6, #-1
 *   0x08352bf0  strb.w ip, [r2, #4]
 *   0x08352bf4  strb r6, [r2, #5]
 *   0x08352bf6  strb.w ip, [r2, #6]
 *   0x08352bfa  strb r6, [r2, #7]
 *   0x08352bfc  b #0x8352b9e
 *   0x08352bfe  ldrh.w lr, [r1, #0xe]
 *   0x08352c02  subs r6, r7, #1
 *   0x08352c04  add r6, ip
 *   0x08352c06  sdiv ip, r6, lr
 *   0x08352c0a  mls r6, lr, ip, r6
 *   0x08352c0e  strh r6, [r2, #6]
 *   0x08352c10  b #0x8352b9e
 *   0x08352c12  movw r1, #0x4c35
 *   0x08352c16  cmp r2, r1
 *   0x08352c18  bne #0x8352c78
 *   0x08352c1a  cmp r7, #0xf
 *   0x08352c1c  bhi #0x8352c3c
 *   0x08352c1e  add r3, sp, #0x88
 *   0x08352c20  add.w r3, r3, r7, lsl #1
 *   0x08352c24  ldrh sl, [r3, #-0x22]
 *   0x08352c28  add r3, sp, #0x88
 *   0x08352c2a  add.w r3, r3, r7, lsl #1
 *   0x08352c2e  ldrh r2, [r3, #-0x24]
 *   0x08352c32  sub.w sl, sl, r2
 *   0x08352c36  uxth.w sl, sl
 *   0x08352c3a  b #0x8352c4a
 *   0x08352c3c  movs r2, #1
 *   0x08352c3e  ldr r1, [pc, #0xc4]
 *   0x08352c40  mov r0, r2
 *   0x08352c42  bl #0x8366168
 *   0x08352c46  mov.w sl, #0
 *   0x08352c4a  ldr r3, [pc, #0x88]
 *   0x08352c4c  ldr.w r2, [fp]
 *   0x08352c50  ldrh r3, [r3]
 *   0x08352c52  ldrh r1, [r2, #0x14]
 *   0x08352c54  ldrh r2, [r2, #0xc]
 *   0x08352c56  adds r3, #0xc
 *   0x08352c58  add r3, sl
 *   0x08352c5a  cmp r3, r2
 *   0x08352c5c  mla r1, r7, r1, r5
 *   0x08352c60  add.w r8, r8, #1
 *   0x08352c64  bls #0x8352ca2
 *   0x08352c66  ldr r1, [pc, #0xa0]
 *   0x08352c68  str.w sl, [sp]
 *   0x08352c6c  mov r3, r4
 *   0x08352c6e  movs r2, #2
 *   0x08352c70  movs r0, #1
 *   0x08352c72  bl #0x8366168
 *   0x08352c76  b #0x8352bb4
 *   0x08352c78  cmp r2, #1
 *   0x08352c7a  bne #0x8352c8c
 *   0x08352c7c  ldr r2, [sp, #0x20]
 *   0x08352c7e  ldrh.w sl, [r2]
 *   0x08352c82  sub.w sl, sl, #0xd
 *   0x08352c86  sdiv sl, sl, r3
 *   0x08352c8a  b #0x8352c36
 *   0x08352c8c  movs r2, #3
 *   0x08352c8e  mov r1, sb
 *   0x08352c90  add r0, sp, #0x44
 *   0x08352c92  bl #0x8342ba0
 *   0x08352c96  add r0, sp, #0x44
 *   0x08352c98  bl #0x834faee
 *   0x08352c9c  uxth.w sl, r0
 *   0x08352ca0  b #0x8352c4a
 *   0x08352ca2  ldr r3, [sp, #0x30]
 *   0x08352ca4  mov r0, sb
 *   0x08352ca6  strd r6, r3, [sp]
 *   0x08352caa  mov r2, sl
 *   0x08352cac  mov r3, r4
 *   0x08352cae  bl #0x8351b28
 *   0x08352cb2  add sb, sl
 *   0x08352cb4  b #0x8352b4a
 *   0x08352cb6  ldr r3, [pc, #0x54]
 *   0x08352cb8  movs r0, #4
 *   0x08352cba  ldrb r6, [r3]
 *   0x08352cbc  bl #0x8351d3c
 *   0x08352cc0  cmp r0, r6
 *   0x08352cc2  it lo
 *   0x08352cc4  mov r0, r6
 *   0x08352cc6  strb r0, [r7]
 *   0x08352cc8  b.w #0x835246c
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834faee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351b28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08352b2a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08352b2a;
L08352b2a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r7 = r7 + r3;
    r3 = 0x04026BBDu;
    { int64_t _d = (int64_t)(r2) - (0x00000027u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000027u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r7 & ~0xFC000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r7;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 + 0x00000001u;
    }
    r3 = 0x04026BC8u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r2 & 0xFFu;
    }
    if (fZ) {
        r1 = 0x00000000u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r8 = 0x00000000u;
L08352b4a:
    r3 = *(volatile uint8_t *)((_frame + 1091));
    r7 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08352bb4;
L08352b56:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    { int64_t _d = (int64_t)(r2) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000AAu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08352c12;
L08352b60:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r1) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000AAu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08352c12;
L08352b68:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = r2;
    r1 = 0x06055773u;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r7;
    r0 = ext_08366168(r0, r1, r2, r3);
    r2 = 0x04026BC8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    if (r3 == 0) goto L08352bca;
L08352b7c:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L08352b80:
    r0 = 0x04025B98u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 340));
    { int64_t _d = (int64_t)(r0) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000008u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142460A8u;
    if (!fZ) goto L08352bce;
L08352b90:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r3 + r0;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 17)) = (uint8_t)r6;
L08352b9e:
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3 + r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r7 = r7 * r1 + r3;
    r3 = 0x04026BBDu;
    r7 = (r7 & ~0xFC000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r7;
L08352bb4:
    r3 = 0x04025B98u;
    r1 = *(volatile uint8_t *)((_frame + 1091));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 340));
    r7 = 0x04026BC9u;
    _res = (r3 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08352cb6;
L08352bc6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r1;
    return r0;
L08352bca:
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08352b80;
L08352bce:
    r2 = r3 + sh_lsl(r3, 1u);
    r2 = r2 + sh_lsl(r2, 3u);
    r2 = r2 + r0;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r3 + r0;
    { uint64_t _s = (uint64_t)(r2) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r7;
    if (r7 != 0) goto L08352bfe;
L08352be8:
    r12 = ~0x00000001u;
    r6 = 0xFFFFFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r6;
    goto L08352b9e;
L08352bfe:
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 + r12;
    r12 = (uint32_t)(lr_ == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)lr_ == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)lr_);
    r6 = r6 - lr_ * r12;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r6;
    goto L08352b9e;
L08352c12:
    r1 = 0x4C35u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08352c78;
L08352c1a:
    { int64_t _d = (int64_t)(r7) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Fu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08352c3c;
L08352c1e:
    r3 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000088u;
    r3 = r3 + sh_lsl(r7, 1u);
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -34));
    r3 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000088u;
    r3 = r3 + sh_lsl(r7, 1u);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -36));
    r10 = r10 - r2;
L08352c36:
    r10 = r10 & 0xFFFFu;
    goto L08352c4a;
L08352c3c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CD4E6u;
    r0 = r2;
    r0 = ext_08366168(r0, r1, r2, r3);
    r10 = 0x00000000u;
L08352c4a:
    r3 = 0x1424535Au;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r10;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 * r1 + r5;
    r8 = r8 + 0x00000001u;
    if ((!fC || fZ)) goto L08352ca2;
L08352c66:
    r1 = 0x06054F50u;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r10;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L08352bb4;
L08352c78:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08352c8c;
L08352c7c:
    r2 = *(volatile uint32_t *)((_frame + 1056));
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r10 = r10 - 0x0000000Du;
    r10 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r10 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r10 / (int32_t)r3);
    goto L08352c36;
L08352c8c:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r0 = ext_0834faee(r0, r1, r2, r3);
    r10 = r0 & 0xFFFFu;
    goto L08352c4a;
L08352ca2:
    r3 = *(volatile uint32_t *)((_frame + 1072));
    r0 = r9;
    *(volatile uint32_t *)((_frame + 1024)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4) = r3;
    r2 = r10;
    r3 = r4;
    r0 = ext_08351b28(r0, r1, r2, r3);
    r9 = r9 + r10;
    goto L08352b4a;
L08352cb6:
    r3 = 0x04026BC6u;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08351d3c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r6;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
    return r0;
    return r0;
}
