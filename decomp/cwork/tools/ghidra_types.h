/* AE2: prelude for compiling Ghidra readable-C view files, which use
 * Ghidra's type names (uint, byte, undefined4, ...) without defining
 * them. Typedefs only — no codegen effect. Passed to every compiler
 * via -include by ae2_probe.py so the reference-view candidates
 * (decomp/src/reference/decompiled/) compile as-is. */
#ifndef AE2_GHIDRA_TYPES_H
#define AE2_GHIDRA_TYPES_H
#include <stdint.h>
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
#endif
