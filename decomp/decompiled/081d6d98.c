/* Ghidra decompilation of flash 0x081D6D98 (FUN_081d6d98) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void FUN_081d6d98(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  undefined4 *puVar4;
  
  iVar1 = iRam081d6e50;
  puVar2 = *(undefined1 **)(iRam081d6e50 + 4);
  puVar3 = *(undefined2 **)(iRam081d6e50 + 8);
  func_0x0830a300(uRam081d6e58,uRam081d6e54,0xb,*puVar3,puVar3[1],puVar3[2],puVar3[3],puVar3[4],
                  puVar3[5],puVar3[6],*puVar2,puVar2[1],puVar2[2],
                  *(undefined1 *)(iRam081d6e50 + 0xc));
  puVar4 = *(undefined4 **)(iVar1 + 0x10);
  func_0x08309260(uRam081d6e58,uRam081d6e5c,9,*puVar4,puVar4[1],puVar4[2],
                  *(undefined1 *)(iVar1 + 0x19),*(undefined1 *)(iVar1 + 0x18),
                  *(undefined1 *)(iVar1 + 0x1a),(int)*(char *)(iVar1 + 0x1b),
                  (int)*(char *)(iVar1 + 0x1c),(int)*(char *)(iVar1 + 0x1d));
  if (*(char *)(iVar1 + 0x24) != '\a') {
    func_0x08309260(uRam081d6e58,uRam081d6e60,9,*(char *)(iVar1 + 0x24),
                    *(undefined1 *)(iVar1 + 0x25),(int)*(char *)(iVar1 + 0x26),
                    (int)*(char *)(iVar1 + 0x27),(int)*(char *)(iVar1 + 0x28),
                    (int)*(char *)(iVar1 + 0x29),(int)*(char *)(iVar1 + 0x2a),
                    (int)*(char *)(iVar1 + 0x2b),(int)*(char *)(iVar1 + 0x2c));
  }
  return;
}

