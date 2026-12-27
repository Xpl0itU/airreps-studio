/*
 * app_fn_082b2a48 -- S865 stock function at 0x082B2A48.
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
 * coverage 3/3 (full).
 * Winning candidate source: ghidra — Ghidra 11.4.2 decompiler output, mechanically adapted by tools/fv_adapt.py (FU adapter spec: FUN_ -> census symbol / ext_ callees, undefinedN typedefs, DAT_ pool words as memory reads);
 * source of record for the proof is
 * cwork/fv/ghidra/fn_082b2a48__082b2a48.c.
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
uint32_t ext_082d189e(uint32_t, uint32_t);
void ext_082d18d0(int, int, int *);
#define DAT_082b2a74 (*(uint32_t *)(uintptr_t)0x082B2A74)
#define DAT_082b2a78 (*(uint32_t *)(uintptr_t)0x082B2A78)

undefined4 fn_082b2a48(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_082b2a74;
  if (*(int *)(DAT_082b2a74 + 0x7f0) == 0) {
    uVar2 = ext_082d189e(0xff,5);
    ext_082d18d0(uVar2,(uint)*(ushort *)(DAT_082b2a78 + 0x7e) * 1000,(int *)(iVar1 + 0x7f0));
  }
  return 1;
}

