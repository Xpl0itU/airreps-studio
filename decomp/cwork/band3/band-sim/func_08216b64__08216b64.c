/*
 * func_08216b64 — S865 CM4 image, flash 0x08216B64, 130 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08216b64  push {r3, r4, r5, lr}
 *   0x08216b66  mov r5, r0
 *   0x08216b68  bl #0x82186b0
 *   0x08216b6c  ldr r3, [r0, #4]
 *   0x08216b6e  cbz r3, #0x8216bd6
 *   0x08216b70  ldrb.w r4, [r3, #0x4c]
 *   0x08216b74  cbnz r4, #0x8216b86
 *   0x08216b76  ldr r1, [pc, #0x70]
 *   0x08216b78  adds r0, r5, #1
 *   0x08216b7a  bl #0x83063fe
 *   0x08216b7e  movs r3, #4
 *   0x08216b80  strb r3, [r5]
 *   0x08216b82  movs r0, #0
 *   0x08216b84  b #0x8216be4
 *   0x08216b86  cmp r4, #2
 *   0x08216b88  bne #0x8216b8e
 *   0x08216b8a  ldr r1, [pc, #0x60]
 *   0x08216b8c  b #0x8216b78
 *   0x08216b8e  cmp r4, #0xff
 *   0x08216b90  bne #0x8216b82
 *   0x08216b92  ldr.w r2, [r3, #0x4f]
 *   0x08216b96  ldrh.w r3, [r3, #0x53]
 *   0x08216b9a  movw r1, #0x12d
 *   0x08216b9e  cmp r2, r1
 *   0x08216ba0  bne #0x8216bb2
 *   0x08216ba2  cmp r3, #0xaa
 *   0x08216ba4  bne #0x8216bb2
 *   0x08216ba6  ldr r1, [pc, #0x48]
 *   0x08216ba8  adds r0, r5, #1
 *   0x08216baa  bl #0x83063fe
 *   0x08216bae  movs r3, #5
 *   0x08216bb0  b #0x8216b80
 *   0x08216bb2  movw r1, #0x53a
 *   0x08216bb6  cmp r2, r1
 *   0x08216bb8  bne #0x8216bc6
 *   0x08216bba  movw r1, #0x4c35
 *   0x08216bbe  cmp r3, r1
 *   0x08216bc0  bne #0x8216bc6
 *   0x08216bc2  ldr r1, [pc, #0x30]
 *   0x08216bc4  b #0x8216ba8
 *   0x08216bc6  movw r1, #0x8a9
 *   0x08216bca  cmp r2, r1
 *   0x08216bcc  bne #0x8216b82
 *   0x08216bce  cmp r3, #1
 *   0x08216bd0  bne #0x8216b82
 *   0x08216bd2  ldr r1, [pc, #0x24]
 *   0x08216bd4  b #0x8216ba8
 *   0x08216bd6  ldr r1, [pc, #0x24]
 *   0x08216bd8  adds r0, r5, #1
 *   0x08216bda  bl #0x83063fe
 *   0x08216bde  movs r3, #5
 *   0x08216be0  ldr r0, [pc, #0x1c]
 *   0x08216be2  strb r3, [r5]
 *   0x08216be4  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063fe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08216b64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08216b64;
L08216b64:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r3 == 0) goto L08216bd6;
L08216b70:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    if (r4 != 0) goto L08216b86;
L08216b76:
    r1 = 0x08310F05u;
L08216b78:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083063fe(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08216b80:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L08216b82:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08216be4;
L08216b86:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216b8e;
L08216b8a:
    r1 = 0x08310F0Au;
    goto L08216b78;
L08216b8e:
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216b82;
L08216b92:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 79));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 83));
    r1 = 0x012Du;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216bb2;
L08216ba2:
    { int64_t _d = (int64_t)(r3) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000AAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216bb2;
L08216ba6:
    r1 = 0x08310F0Fu;
L08216ba8:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083063fe(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08216b80;
L08216bb2:
    r1 = 0x053Au;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216bc6;
L08216bba:
    r1 = 0x4C35u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216bc6;
L08216bc2:
    r1 = 0x08310F15u;
    goto L08216ba8;
L08216bc6:
    r1 = 0x08A9u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216b82;
L08216bce:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08216b82;
L08216bd2:
    r1 = 0x08310F1Bu;
    goto L08216ba8;
L08216bd6:
    r1 = 0x08310F21u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083063fe(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x03FFFFF1u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L08216be4:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
