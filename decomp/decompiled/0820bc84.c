/* Ghidra decompilation of flash 0x0820BC84 (FUN_0820bc84) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 FUN_0820bc84(undefined4 param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  ushort uVar6;
  
  func_0x0820c178();
  iVar4 = func_0x081fa5c8();
  puVar2 = puRam0820bd34;
  iVar1 = iRam0820bd30;
  if (iVar4 == 1) {
    func_0x0820c17c();
    func_0x08309260(uRam0820bd28,uRam0820bd2c,0);
    uVar5 = 1;
  }
  else if ((*(ushort *)(iRam0820bd30 + 0x24) & 1) == 0) {
    func_0x0820c180(puRam0820bd34,*(ushort *)(iRam0820bd30 + 0x24) & 1,8);
    *(undefined4 *)(puVar2 + 4) = param_1;
    iVar4 = func_0x08209c20();
    if ((iVar4 == 0) && (iVar4 = func_0x08209388(), iVar4 == 0)) {
      func_0x082096c0();
      uVar6 = 0;
    }
    else {
      uVar6 = (*puRam0820bd3c ^ 1) & 1;
    }
    func_0x082096f4(0);
    if (puVar2[1] != '\0') {
      *puVar2 = 1;
    }
    uVar3 = uRam0820bd40;
    uVar5 = uRam0820bd28;
    if ((uVar6 == 0) || (puVar2[1] != '\0')) {
      *(ushort *)(iVar1 + 0x24) = *(ushort *)(iVar1 + 0x24) | 1;
      func_0x08309260(uVar5,uVar3,0);
      func_0x0820c17c();
      uVar5 = 0xb;
    }
    else {
      func_0x08309260(uRam0820bd28,uRam0820bd38,0);
      func_0x0820c17c();
      uVar5 = 0;
    }
  }
  else {
    func_0x0820c17c();
    uVar5 = 2;
  }
  return uVar5;
}

