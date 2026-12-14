/*
 * boot_08005170 — boot region, flash 0x08005170, 124 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08005170  push {r4, r5, lr}
 *   0x08005172  cmp r0, #2
 *   0x08005174  mov.w r3, #0
 *   0x08005178  sub sp, #0x14
 *   0x0800517a  strd r3, r3, [sp, #4]
 *   0x0800517e  itet ne
 *   0x08005180  ldr r3, [pc, #0x60]
 *   0x08005182  ldr r4, [pc, #0x64]
 *   0x08005184  add.w r0, r3, r0, lsl #2
 *   0x08005188  add r1, sp, #4
 *   0x0800518a  it ne
 *   0x0800518c  ldr.w r4, [r0, #0x400]
 *   0x08005190  mov.w r0, #1
 *   0x08005194  it ne
 *   0x08005196  adds r4, #0x24
 *   0x08005198  bl #0x800c0e0
 *   0x0800519c  movs r5, #0
 *   0x0800519e  add r0, sp, #0xc
 *   0x080051a0  bl #0x800b818
 *   0x080051a4  ldr r3, [r4]
 *   0x080051a6  ands r3, r3, #1
 *   0x080051aa  beq #0x80051d8
 *   0x080051ac  add r1, sp, #8
 *   0x080051ae  movs r0, #1
 *   0x080051b0  bl #0x800c0e0
 *   0x080051b4  ldrd r2, r3, [sp, #4]
 *   0x080051b8  subs r3, r3, r2
 *   0x080051ba  cmp r3, #0x64
 *   0x080051bc  bls #0x80051c8
 *   0x080051be  add r1, sp, #4
 *   0x080051c0  movs r0, #1
 *   0x080051c2  bl #0x800c0e0
 *   0x080051c6  adds r5, #1
 *   0x080051c8  cmp r5, #0x64
 *   0x080051ca  ldr r0, [sp, #0xc]
 *   0x080051cc  bhi #0x80051d4
 *   0x080051ce  bl #0x800b808
 *   0x080051d2  b #0x800519e
 *   0x080051d4  mov.w r3, #-1
 *   0x080051d8  ldr r0, [sp, #0xc]
 *   0x080051da  bl #0x800b808
 *   0x080051de  mov r0, r3
 *   0x080051e0  add sp, #0x14
 *   0x080051e2  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08005170"), used))
uint32_t boot_08005170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L08005170;
L08005170:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    *(uint32_t *)((_frame + 996)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r3;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x04005B6Cu;
    }
    if (_itfZ) {
        r4 = 0xA21E0038u;
    }
    if (!_itfZ) {
        r0 = r3 + sh_lsl(r0, 2u);
    }
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 1024));
    }
    r0 = 0x00000001u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        { uint64_t _s = (uint64_t)(r4) + (0x00000024u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r4) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r4 = _res;
    }
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800519e:
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080051d8;
L080051ac:
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r2 = *(uint32_t *)((_frame + 996));
    r3 = *(uint32_t *)((uint8_t *)((_frame + 996)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080051c8;
L080051be:
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L080051c8:
    { int64_t _d = (int64_t)(r5) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000064u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(uint32_t *)((_frame + 1004));
    if ((fC && !fZ)) goto L080051d4;
L080051ce:
    r0 = ext_0800b808(r0, r1, r2, r3);
    goto L0800519e;
L080051d4:
    r3 = 0xFFFFFFFFu;
L080051d8:
    r0 = *(uint32_t *)((_frame + 1004));
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
