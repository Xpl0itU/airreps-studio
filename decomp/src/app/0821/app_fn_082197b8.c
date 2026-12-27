/*
 * app_fn_082197b8 -- S865 stock function at 0x082197B8.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FV run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 12/12 (full).
 * Winning candidate source: ghidra — Ghidra 11.4.2 decompiler output, mechanically adapted by tools/fv_adapt.py (FU adapter spec: FUN_ -> census symbol / ext_ callees, undefinedN typedefs, DAT_ pool words as memory reads);
 * source of record for the proof is
 * cwork/fv/ghidra/fn_082197b8__082197b8.c.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint32_t uint;
typedef uint16_t ushort;
typedef uint8_t uchar;
typedef uint8_t byte;
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t code;
#define CONCAT88(a, b) ((uint64_t)(uint64_t)(a) << 32 | (uint32_t)(b))
#define CONCAT44(a, b) ((uint64_t)(uint32_t)(a) << 32 | (uint32_t)(b))
#define CONCAT42(a, b) ((uint64_t)(uint32_t)(a) << 16 | (uint16_t)(b))
#define CONCAT24(a, b) ((uint32_t)(uint16_t)(a) << 32 | (uint32_t)(b))
#define CONCAT22(a, b) ((uint32_t)(uint16_t)(a) << 16 | (uint16_t)(b))
#define CONCAT21(a, b) ((uint32_t)(uint16_t)(a) << 8 | (uint8_t)(b))
#define CONCAT12(a, b) ((uint32_t)(uint8_t)(a) << 16 | (uint16_t)(b))
#define CONCAT11(a, b) ((uint16_t)(uint8_t)(a) << 8 | (uint8_t)(b))
#define CARRY4(a, b) ((uint32_t)(((uint64_t)(uint32_t)(a) + \
    (uint32_t)(b)) >> 32))
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(undefined1 *, int, int);
#define DAT_08219824 (*(uint32_t *)(uintptr_t)0x08219824)

void fn_082197b8(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  undefined1 auStack_34 [24];
  
  if ((param_1 == 0) || (param_3 == 0)) {
    ext_08267e20(DAT_08219824 + 0x47,DAT_08219824,0x524);
  }
  while (bVar4 = param_3 != 0, param_3 = param_3 - 1, bVar4) {
    uVar2 = 0;
    iVar3 = param_1;
    while (iVar1 = iVar3, uVar2 < param_3) {
      uVar2 = uVar2 + 1;
      iVar3 = iVar1 + 0x14;
      if ((param_2 == 2) && (*(uint *)(iVar1 + 0xc) < *(uint *)(iVar1 + 0x20))) {
        ext_08309de0(auStack_34,iVar1,0x14);
        ext_08309de0((undefined1 *)(uintptr_t)iVar1,iVar3,0x14);
        ext_08309de0((undefined1 *)(uintptr_t)iVar3,(int)(uintptr_t)auStack_34,0x14);
      }
    }
  }
  return;
}

