/*
 * boot_0800c008 — boot region, flash 0x0800C008, 216 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800c008  push {r3, r4, r5, lr}
 *   0x0800c00a  vpush {d8}
 *   0x0800c00e  ldr r4, [pc, #0xb8]
 *   0x0800c010  ldr r5, [pc, #0xb8]
 *   0x0800c012  ldrb r3, [r4]
 *   0x0800c014  cmp r3, #1
 *   0x0800c016  vmov s16, r0
 *   0x0800c01a  beq #0x800c02e
 *   0x0800c01c  bl #0x800b8c0
 *   0x0800c020  movs r3, #0x10
 *   0x0800c022  str r3, [r5, #8]
 *   0x0800c024  movw r3, #0x301
 *   0x0800c028  str r3, [r5]
 *   0x0800c02a  movs r3, #1
 *   0x0800c02c  strb r3, [r4]
 *   0x0800c02e  ldr r4, [pc, #0xa0]
 *   0x0800c030  ldr.w r0, [r4, #0x46c]
 *   0x0800c034  sub.w r0, r0, #0x8000
 *   0x0800c038  bl #0x8008af8
 *   0x0800c03c  movw r3, #0xbb8
 *   0x0800c040  cmp r0, r3
 *   0x0800c042  ble #0x800c07e
 *   0x0800c044  movs r2, #0x63
 *   0x0800c046  movs r1, #3
 *   0x0800c048  movs r0, #1
 *   0x0800c04a  bl #0x800bab4
 *   0x0800c04e  cbz r0, #0x800c0b2
 *   0x0800c050  bl #0x80060dc
 *   0x0800c054  mov r2, r0
 *   0x0800c056  mov r3, r1
 *   0x0800c058  adr r1, #0x64
 *   0x0800c05a  ldrd r0, r1, [r1]
 *   0x0800c05e  bl #0x8006424
 *   0x0800c062  ldr r3, [pc, #0x70]
 *   0x0800c064  movs r2, #0
 *   0x0800c066  bl #0x80061d0
 *   0x0800c06a  bl #0x80065f4
 *   0x0800c06e  vmov s15, r0
 *   0x0800c072  vcvt.u32.f32 s15, s15
 *   0x0800c076  vmov r3, s15
 *   0x0800c07a  str.w r3, [r4, #0x46c]
 *   0x0800c07e  addw r3, r4, #0x46c
 *   0x0800c082  vldr s14, [r3]
 *   0x0800c086  vldr s13, [pc, #0x50]
 *   0x0800c08a  ldr r2, [r5, #0x18]
 *   0x0800c08c  vcvt.f32.u32 s14, s14
 *   0x0800c090  vcvt.f32.u32 s16, s16
 *   0x0800c094  vdiv.f32 s15, s14, s13
 *   0x0800c098  movs r3, #0
 *   0x0800c09a  vmul.f32 s15, s15, s16
 *   0x0800c09e  vcvt.u32.f32 s15, s15
 *   0x0800c0a2  vmov r1, s15
 *   0x0800c0a6  cmp r3, r1
 *   0x0800c0a8  bls #0x800c0b8
 *   0x0800c0aa  vpop {d8}
 *   0x0800c0ae  movs r0, #0
 *   0x0800c0b0  pop {r3, r4, r5, pc}
 *   0x0800c0b2  vldr s15, [pc, #0x28]
 *   0x0800c0b6  b #0x800c072
 *   0x0800c0b8  ldr r3, [r5, #0x18]
 *   0x0800c0ba  subs r3, r3, r2
 *   0x0800c0bc  b #0x800c0a2
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
/* Task HU candidate correction 2: u32_to_f32/s32_to_f32 are
   always_inline. As plain statics gcc emitted them out of line,
   outside the .text.func section vma_bytes extracts, and the
   candidate called one byte past its own image (into the
   original's neighbouring bytes — invisible while the original
   never completed). Semantics unchanged; emission only. */
/* Task HU candidate correction: the two loads of the GPT counter at 0xA2130418 ([r5+0x18]) are volatile-qualified; the unpatched SIM render compiled the wait loop to a b . spin (verified by disassembly). No other statement changed. */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080060dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080061d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08006424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080065f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008af8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800bab4(uint32_t, uint32_t, uint32_t, uint32_t);

/* Task CN: IEEE-754 binary32 helpers in integer arithmetic.
   The candidate compiles under the fixed soft-float-ABI flags, so
   C float arithmetic would emit __aeabi_* libcalls the VMA link
   cannot bind; the VFP register file is modelled as bit patterns
   and these helpers implement the operations (round-to-nearest
   even, gradual underflow, ARM NaN/overflow conversion rules). */
static inline __attribute__((always_inline)) uint32_t _f32_pack(int sign, int exp, uint64_t sig, int sticky)
{   /* sig: significand with the hidden bit at position 63 when
       normalised; exp is the unbiased exponent of that bit.
       Rounds to 24 bits and packs, handling denormals/overflow. */
    if (sig == 0) return ((uint32_t)sign << 31);
    while (!(sig >> 63)) { sig <<= 1; exp--; }
    if (exp > 127) return ((uint32_t)sign << 31) | 0x7F800000u;
    if (exp < -126) {
        int sh = -126 - exp;
        if (sh > 24) return ((uint32_t)sign << 31);
        sticky |= (sig & ((1ull << (39 + sh)) - 1)) != 0;
        sig >>= (39 + sh);
        if ((sig & 1u) && (sticky || (sig & 2u))) sig += 2;
        sig >>= 1;
        return ((uint32_t)sign << 31) | (uint32_t)sig;
    }
    sticky |= (sig & ((1ull << 39) - 1)) != 0;
    sig >>= 39;
    if ((sig & 1u) && (sticky || (sig & 2u))) {
        sig += 2;
        if (sig >> 25) { sig >>= 1; exp++; }
    }
    sig >>= 1;
    if (exp > 127) return ((uint32_t)sign << 31) | 0x7F800000u;
    return ((uint32_t)sign << 31) | ((uint32_t)(exp + 127) << 23)
        | (uint32_t)(sig & 0x7FFFFFu);
}
static inline __attribute__((always_inline)) void _f32_unpack(uint32_t a, int *sign, int *exp, uint64_t *sig)
{   *sign = (int)(a >> 31);
    *exp = (int)((a >> 23) & 0xFFu);
    *sig = a & 0x7FFFFFu;
    if (*exp == 0) { *exp = -126; *sig <<= 40; }
    else { *exp -= 127; *sig = (*sig | 0x800000u); *sig <<= 40; }
    while (*sig && !(*sig >> 63)) { *sig <<= 1; (*exp)--; }
}
static inline __attribute__((always_inline)) int _f32_isnan(uint32_t a)
{ return ((a >> 23) & 0xFFu) == 0xFFu && (a & 0x7FFFFFu); }
static inline __attribute__((always_inline)) int _f32_isinf(uint32_t a)
{ return (a & 0x7FFFFFFFu) == 0x7F800000u; }
static inline __attribute__((always_inline)) uint32_t f32_addsub(uint32_t a, uint32_t b, int sub)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    if (sub) b ^= 0x80000000u;
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) || _f32_isinf(b)) {
        if (_f32_isinf(a) && _f32_isinf(b) && (a ^ b) >> 31)
            return 0x7FC00000u;
        return _f32_isinf(a) ? a : b;
    }
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    if (ma == 0 && mb == 0)
        return (sa && sb) ? 0x80000000u : 0u;
    if (ma == 0) return b;
    if (mb == 0) return a;
    /* align to the larger exponent, keeping a sticky bit */
    int sticky = 0;
    if (ea > eb) {
        int sh = ea - eb;
        if (sh >= 64) { sticky = mb != 0; mb = 0; }
        else { sticky = (mb & ((1ull << sh) - 1)) != 0; mb >>= sh; }
        eb = ea;
    } else if (eb > ea) {
        int sh = eb - ea;
        if (sh >= 64) { sticky = ma != 0; ma = 0; }
        else { sticky = (ma & ((1ull << sh) - 1)) != 0; ma >>= sh; }
        ea = eb;
    }
    uint64_t m; int sign;
    if (sa == sb) {
        m = ma + mb; sign = sa;
        if (m < ma) { m = (m >> 1) | (1ull << 63); ea++; }
    } else if (ma >= mb) {
        m = ma - mb; sign = sa;
        if (sticky && m) m -= 1;
    } else {
        m = mb - ma; sign = sb;
        if (sticky && m) m -= 1;
    }
    if (m == 0) return 0u;
    return _f32_pack(sign, ea, m, sticky);
}
static inline __attribute__((always_inline)) uint32_t f32_mul(uint32_t a, uint32_t b)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    int sign = (int)((a ^ b) >> 31);
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) || _f32_isinf(b)) {
        if ((a & 0x7FFFFFFFu) == 0 || (b & 0x7FFFFFFFu) == 0)
            return 0x7FC00000u;
        return ((uint32_t)sign << 31) | 0x7F800000u;
    }
    if ((a & 0x7FFFFFFFu) == 0 || (b & 0x7FFFFFFFu) == 0)
        return (uint32_t)sign << 31;
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    /* 24-bit significands at bit 63: product of the top 24 bits */
    uint64_t x = ma >> 40, y = mb >> 40;
    uint64_t p = x * y;               /* up to 48 bits, hidden at 47 */
    return _f32_pack(sign, ea + eb + 1, p << 16, 0);
}
static inline __attribute__((always_inline)) uint32_t f32_div(uint32_t a, uint32_t b)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    int sign = (int)((a ^ b) >> 31);
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) && _f32_isinf(b)) return 0x7FC00000u;
    if (_f32_isinf(a)) return ((uint32_t)sign << 31) | 0x7F800000u;
    if (_f32_isinf(b)) return (uint32_t)sign << 31;
    if ((b & 0x7FFFFFFFu) == 0) {
        if ((a & 0x7FFFFFFFu) == 0) return 0x7FC00000u;
        return ((uint32_t)sign << 31) | 0x7F800000u;
    }
    if ((a & 0x7FFFFFFFu) == 0) return (uint32_t)sign << 31;
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    uint64_t x = ma >> 40, y = mb >> 40;   /* 24-bit significands */
    /* quotient with 40 fraction bits, by restoring long division
       in 32-bit steps (a 64-bit '/' would emit __aeabi_uldivmod
       under the soft-float-ABI flags) */
    uint64_t q = 0, r = x;
    int bit;
    for (bit = 40; bit >= 0; bit--) {
        if (r >= y) { q |= (1ull << bit); r -= y; }
        r <<= 1;
    }
    r >>= 1;
    int exp = ea - eb + 23;
    /* q represents (x/y) * 2^40 with x/y in [0.5, 2); normalise
       so the hidden bit sits at position 63 */
    while (!(q >> 63)) { q <<= 1; exp--; }
    return _f32_pack(sign, exp, q, r != 0);
}
static inline __attribute__((always_inline)) uint32_t f32_cmp_flags(uint32_t a, uint32_t b)
{   /* returns NZCV in bits 31..28 as vmrs apsr_nzcv would */
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x30000000u;
    uint32_t x = a & 0x7FFFFFFFu, y = b & 0x7FFFFFFFu;
    int cmp;
    if (x == 0 && y == 0) cmp = 0;
    else if ((a >> 31) != (b >> 31)) cmp = (a >> 31) ? -1 : 1;
    else if (x == y) cmp = 0;
    else cmp = (x > y) ? 1 : -1, cmp = (a >> 31) ? -cmp : cmp;
    if (cmp == 0) return 0x60000000u;       /* Z=1 C=1 */
    if (cmp < 0) return 0x80000000u;        /* N=1 */
    return 0x20000000u;                     /* C=1 */
}
static inline __attribute__((always_inline)) uint32_t f32_to_u32(uint32_t a)
{   int s, e; uint64_t m;
    if (_f32_isnan(a)) return 0;
    if (a >> 31) return 0;
    if (_f32_isinf(a)) return 0xFFFFFFFFu;
    _f32_unpack(a, &s, &e, &m);
    if (e < 0) return 0;
    if (e >= 32) return 0xFFFFFFFFu;
    return (uint32_t)(m >> (63 - e));
}
static inline __attribute__((always_inline)) uint32_t f32_to_s32(uint32_t a)
{   int s, e; uint64_t m;
    if (_f32_isnan(a)) return 0;
    if (_f32_isinf(a)) return (a >> 31) ? 0x80000000u : 0x7FFFFFFFu;
    _f32_unpack(a, &s, &e, &m);
    if (e < 0) return 0;
    if (e >= 31) return s ? 0x80000000u : 0x7FFFFFFFu;
    uint32_t v = (uint32_t)(m >> (63 - e));
    return s ? (0u - v) : v;
}
static inline __attribute__((always_inline)) uint32_t u32_to_f32(uint32_t v)
{   if (!v) return 0;
    int e = 31;
    while (!(v >> e)) e--;
    uint64_t sig = (uint64_t)v << (63 - e);
    return _f32_pack(0, e, sig, 0);
}
static inline __attribute__((always_inline)) uint32_t s32_to_f32(uint32_t v)
{   if (!v) return 0;
    int s = (int)(v >> 31);
    uint32_t mag = s ? (0u - v) : v;
    int e = 31;
    while (!(mag >> e)) e--;
    uint64_t sig = (uint64_t)mag << (63 - e);
    return _f32_pack(s, e, sig, 0);
}
__attribute__((section(".text.func_0800c008"), used))
uint32_t boot_0800c008(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    uint32_t _s[32] = {0}; uint32_t _vflags = 0; (void)_vflags;
    goto L0800c008;
L0800c008:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 1000) = _s[16];
    *(uint32_t *)(_frame + 1004) = _s[17];
    r4 = 0x04021D30u;
    r5 = 0xA2130400u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _s[16] = r0;
    if (fZ) goto L0800c02e;
L0800c01c:
    r0 = ext_0800b8c0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r3;
    r3 = 0x0301u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L0800c02e:
    r4 = 0x04015000u;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1132));
    r0 = r0 - 0x00008000u;
    r0 = ext_08008af8(r0, r1, r2, r3);
    r3 = 0x0BB8u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0800c07e;
L0800c044:
    r2 = 0x00000063u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bab4(r0, r1, r2, r3);
    if (r0 == 0) goto L0800c0b2;
L0800c050:
    r0 = ext_080060dc(r0, r1, r2, r3);
    r2 = r0;
    r3 = r1;
    r1 = 0x0800C0C0u;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4);
    r0 = ext_08006424(r0, r1, r2, r3);
    r3 = 0x40590000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080061d0(r0, r1, r2, r3);
    r0 = ext_080065f4(r0, r1, r2, r3);
    _s[15] = r0;
L0800c072:
    _s[15] = f32_to_u32(_s[15]);
    r3 = _s[15];
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1132)) = (uint32_t)r3;
L0800c07e:
    r3 = r4 + 0x0000046Cu;
    _s[14] = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    _s[13] = 0x447A0000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    _s[14] = u32_to_f32(_s[14]);
    _s[16] = u32_to_f32(_s[16]);
    _s[15] = f32_div(_s[14], _s[13]);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _s[15] = f32_mul(_s[15], _s[16]);
    _s[15] = f32_to_u32(_s[15]);
L0800c0a2:
    r1 = _s[15];
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800c0b8;
L0800c0aa:
    _s[16] = *(uint32_t *)(_frame + 1000);
    _s[17] = *(uint32_t *)(_frame + 1004);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800c0b2:
    _s[15] = 0x00000000u;
    goto L0800c072;
L0800c0b8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800c0a2;
    return r0;
}
