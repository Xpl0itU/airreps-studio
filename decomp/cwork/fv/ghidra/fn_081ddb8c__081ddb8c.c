/*
 * fn_081ddb8c — S865 CM4 image, flash 0x081DDB8C.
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
uint32_t ext_081de2f4();
uint32_t ext_081deb70();

undefined4 fn_081ddb8c(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  
  if (((param_2 == 0) || (param_3 == 0)) || (0xc < param_1 + param_3)) {
    uVar1 = 0xfffffffe;
  }
  else {
    ext_081de2f4(0,1);
    uVar1 = ext_081deb70(param_1,param_2,param_3);
    ext_081de2f4(0);
  }
  return uVar1;
}

