/*
 * fn_082e4720 — S865 CM4 image, flash 0x082E4720, 390 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082e4720  push {r4, r5, r6, r7, lr}
 *   0x082e4722  ldr.w r3, [r0, #0x204]
 *   0x082e4726  ldrh r2, [r3]
 *   0x082e4728  add r3, r2
 *   0x082e472a  ldr r2, [r0, #8]
 *   0x082e472c  ldr r3, [r3, #0xc]
 *   0x082e472e  ldrh r1, [r3, #0x14]
 *   0x082e4730  subs r2, r2, r1
 *   0x082e4732  lsls r2, r2, #0x10
 *   0x082e4734  sub sp, #0x2c
 *   0x082e4736  mov r4, r0
 *   0x082e4738  bmi.w #0x82e487e
 *   0x082e473c  ldr.w r1, [r0, #0xd8]
 *   0x082e4740  ldrb r5, [r3, #2]
 *   0x082e4742  ldrb r2, [r1, #7]
 *   0x082e4744  and r2, r2, #0xf
 *   0x082e4748  cmp r2, #1
 *   0x082e474a  mov.w r0, #0
 *   0x082e474e  itee eq
 *   0x082e4750  ldrb r6, [r3, #3]
 *   0x082e4752  mov r6, r5
 *   0x082e4754  ldrb r5, [r3, #3]
 *   0x082e4756  strb.w r0, [r4, #0x208]
 *   0x082e475a  ldrb r2, [r3, #1]
 *   0x082e475c  strb.w r2, [r4, #0x64]
 *   0x082e4760  ldr r2, [r3, #0x2c]
 *   0x082e4762  str r2, [r4, #0x60]
 *   0x082e4764  ldrh r2, [r3, #0x10]
 *   0x082e4766  strh.w r2, [r4, #0x74]
 *   0x082e476a  ldrh r2, [r3, #0xe]
 *   0x082e476c  strh.w r2, [r4, #0x76]
 *   0x082e4770  strh r2, [r1, #0x3c]
 *   0x082e4772  ldr.w r2, [r4, #0xd4]
 *   0x082e4776  subs r1, r6, #2
 *   0x082e4778  rsbs r7, r1, #0
 *   0x082e477a  adcs r7, r1
 *   0x082e477c  ldrb r1, [r2, #8]
 *   0x082e477e  bfi r1, r7, #0, #1
 *   0x082e4782  strb r1, [r2, #8]
 *   0x082e4784  ldr.w r2, [r4, #0xd4]
 *   0x082e4788  sub.w ip, r5, #2
 *   0x082e478c  ldrb r1, [r2, #8]
 *   0x082e478e  rsbs.w r7, ip, #0
 *   0x082e4792  adc.w r7, r7, ip
 *   0x082e4796  bfi r1, r7, #1, #1
 *   0x082e479a  strb r1, [r2, #8]
 *   0x082e479c  ldr r2, [r3, #0x24]
 *   0x082e479e  str r2, [r4, #0x5c]
 *   0x082e47a0  ldr r2, [r3, #0x28]
 *   0x082e47a2  str r2, [r4, #0x78]
 *   0x082e47a4  cmp r6, #0x80
 *   0x082e47a6  bne #0x82e47ce
 *   0x082e47a8  ldr.w r2, [r4, #0xd4]
 *   0x082e47ac  ldrb r1, [r2, #9]
 *   0x082e47ae  movs r7, #4
 *   0x082e47b0  bfi r1, r7, #4, #4
 *   0x082e47b4  strb r1, [r2, #9]
 *   0x082e47b6  ldr.w r1, [r4, #0xd4]
 *   0x082e47ba  ldrb r2, [r1, #8]
 *   0x082e47bc  orr r2, r2, #0xc
 *   0x082e47c0  strb r2, [r1, #8]
 *   0x082e47c2  ldr.w r2, [r4, #0xd4]
 *   0x082e47c6  ldrb r1, [r2, #8]
 *   0x082e47c8  bfi r1, r0, #4, #2
 *   0x082e47cc  strb r1, [r2, #8]
 *   0x082e47ce  cmp r5, #0x80
 *   0x082e47d0  bne #0x82e47f8
 *   0x082e47d2  ldr.w r2, [r4, #0xd4]
 *   0x082e47d6  ldrb r1, [r2, #0xb]
 *   0x082e47d8  movs r0, #4
 *   0x082e47da  bfi r1, r0, #4, #4
 *   0x082e47de  strb r1, [r2, #0xb]
 *   0x082e47e0  ldr.w r1, [r4, #0xd4]
 *   0x082e47e4  ldrb r2, [r1, #0xa]
 *   0x082e47e6  orr r2, r2, #0xc0
 *   0x082e47ea  strb r2, [r1, #0xa]
 *   0x082e47ec  ldr.w r2, [r4, #0xd4]
 *   0x082e47f0  ldrb r1, [r2, #0xa]
 *   0x082e47f2  bfc r1, #4, #2
 *   0x082e47f6  strb r1, [r2, #0xa]
 *   0x082e47f8  ldr r0, [r3, #0x1c]
 *   0x082e47fa  cmp r0, #0
 *   0x082e47fc  add.w r1, r4, #0x80
 *   0x082e4800  bge #0x82e4882
 *   0x082e4802  rsbs r0, r0, #0
 *   0x082e4804  str r0, [r3, #0x1c]
 *   0x082e4806  mov r2, r1
 *   0x082e4808  str r1, [sp, #0x24]
 *   0x082e480a  bl #0x83095d0
 *   0x082e480e  ldr.w r3, [r4, #0x80]
 *   0x082e4812  str.w r3, [r4, #0x88]
 *   0x082e4816  ldrh.w r3, [r4, #0x84]
 *   0x082e481a  strh.w r3, [r4, #0x8c]
 *   0x082e481e  ldrb.w r3, [r4, #0x64]
 *   0x082e4822  ldr r0, [r4, #0x5c]
 *   0x082e4824  ldr r1, [sp, #0x24]
 *   0x082e4826  subs r3, #1
 *   0x082e4828  muls r0, r3, r0
 *   0x082e482a  add.w r2, r4, #0xa0
 *   0x082e482e  bl #0x8309500
 *   0x082e4832  ldrb r3, [r4]
 *   0x082e4834  lsls r3, r3, #0x1c
 *   0x082e4836  bpl #0x82e488c
 *   0x082e4838  mov r0, r4
 *   0x082e483a  bl #0x830a140
 *   0x082e483e  strd r6, r5, [sp, #0x18]
 *   0x082e4842  ldr.w r3, [r4, #0xd8]
 *   0x082e4846  ldr r1, [pc, #0x60]
 *   0x082e4848  ldrh r3, [r3, #0x3c]
 *   0x082e484a  str r3, [sp, #0x14]
 *   0x082e484c  ldrh.w r3, [r4, #0x76]
 *   0x082e4850  str r3, [sp, #0x10]
 *   0x082e4852  ldrh.w r3, [r4, #0x74]
 *   0x082e4856  str r3, [sp, #0xc]
 *   0x082e4858  ldr r3, [r4, #0x5c]
 *   0x082e485a  str r3, [sp, #8]
 *   0x082e485c  ldrb.w r3, [r4, #0x64]
 *   0x082e4860  str r3, [sp, #4]
 *   0x082e4862  ldr r3, [r4, #8]
 *   0x082e4864  str r3, [sp]
 *   0x082e4866  movs r2, #9
 *   0x082e4868  ldrb r3, [r4, #3]
 *   0x082e486a  movs r0, #1
 *   0x082e486c  bl #0x81fd39c
 *   0x082e4870  ldr.w r0, [r4, #0x204]
 *   0x082e4874  bl #0x8309150
 *   0x082e4878  movs r3, #0
 *   0x082e487a  str.w r3, [r4, #0x204]
 *   0x082e487e  add sp, #0x2c
 *   0x082e4880  pop {r4, r5, r6, r7, pc}
 *   0x082e4882  mov r2, r1
 *   0x082e4884  str r1, [sp, #0x24]
 *   0x082e4886  bl #0x8309500
 *   0x082e488a  b #0x82e480e
 *   0x082e488c  ldr.w r2, [r4, #0x88]
 *   0x082e4890  ldrh.w r3, [r4, #0x8c]
 *   0x082e4894  str.w r2, [r4, #0x90]
 *   0x082e4898  strh.w r3, [r4, #0x94]
 *   0x082e489c  str.w r2, [r4, #0x98]
 *   0x082e48a0  strh.w r3, [r4, #0x9c]
 *   0x082e48a4  b #0x82e483e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd39c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a140(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e4720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e4720;
L082e4720:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 516));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = sh_lsl(r2, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    if (fN) goto L082e487e;
L082e473c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 216));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    r2 = (r2 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    /* itee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    }
    if (!fZ) {
        r6 = r5;
    }
    if (!fZ) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 520)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 118)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 60)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r7) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r1 = (r1 & ~0x00000001u) | ((r7 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r12 = r5 - 0x00000002u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r7) + (r12) + fC;
      _res = (uint32_t)_s; }
    r7 = _res;
    r1 = (r1 & ~0x00000002u) | ((r7 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000080u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e47ce;
L082e47a8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    r7 = 0x00000004u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~0x000000F0u) | ((r7 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r2 = (r2 | 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r1 = (r1 & ~0x00000030u) | ((r0 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
L082e47ce:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e47f8;
L082e47d2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    r2 = (r2 | 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 10)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r1 &= ~0x00000030u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r1;
L082e47f8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000080u;
    if ((fN == fV)) goto L082e4882;
L082e4802:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r0;
    r2 = r1;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = ext_083095d0(r0, r1, r2, r3);
L082e480e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    r1 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000000A0u;
    r0 = ext_08309500(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082e488c;
L082e4838:
    r0 = r4;
    r0 = ext_0830a140(r0, r1, r2, r3);
L082e483e:
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    r1 = 0x060D221Bu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 118));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd39c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516)) = (uint32_t)r3;
L082e487e:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e4882:
    r2 = r1;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = ext_08309500(r0, r1, r2, r3);
    goto L082e480e;
L082e488c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 144)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 148)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint16_t)r3;
    goto L082e483e;
    return r0;
}
