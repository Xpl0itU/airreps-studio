/*
 * fn_0823197c — S865 CM4 image, flash 0x0823197C.
 * GENERATED candidate (Ghidra 11.4.2 decompiler output,
 * Task FV mechanical adapter fv_adapt.py) — FUN_ renamed
 * to the census symbol / ext_ callees, DAT_ pool words
 * as memory reads. Proof decides: this file converts
 * nothing until the ae2_probe ladder records C-byte or
 * C-semantic for it.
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
uint32_t ext_081e7538();
uint32_t ext_083062e0();
uint32_t ext_08306458();
#define PTR_DAT_082319bc ((uint32_t)(uintptr_t)0x082319BC)
#define PTR_DAT_082319c0 ((uint32_t)(uintptr_t)0x082319C0)
#define PTR_s__s_d_s_082319c4 ((uint32_t)(uintptr_t)0x082319C4)
#define PTR_s__port__082319c8 ((uint32_t)(uintptr_t)0x082319C8)

int fn_0823197c(uint param_1)

{
  int iVar1;
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [16];
  
  if (param_1 < 0x10) {
    ext_08306458(auStack_20,PTR_DAT_082319bc,6);
    ext_083062e0(auStack_18,0x10,PTR_s__s_d_s_082319c4,PTR_s__port__082319c8,param_1,
                 PTR_DAT_082319c0);
    iVar1 = ext_081e7538(auStack_20,auStack_18);
    if (iVar1 != 0) {
      iVar1 = 1;
    }
  }
  else {
    iVar1 = 2;
  }
  return iVar1;
}

