/* Ghidra decompilation of flash 0x082A35E4 (FUN_082a35e4) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_082a35e4(int param_1,int param_2)

{
  int iVar1;
  
  for (iVar1 = 1; iVar1 != 0x29; iVar1 = iVar1 + 1) {
    if (*(char *)(param_2 + iVar1) != '\x7f') {
      *(char *)(param_1 + 3 + iVar1) = *(char *)(param_2 + iVar1);
    }
  }
  return;
}

