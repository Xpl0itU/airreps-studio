/* Ghidra decompilation of flash 0x08235C6C (FUN_08235c6c) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_08235c6c(int param_1,undefined4 param_2,uint param_3)

{
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 4) = param_2;
  *(uint *)(param_1 + 8) = param_3 & 0xfffffffe;
  *(undefined2 *)(param_1 + 0x18) = 0;
  return;
}

