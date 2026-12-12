
void FUN_00051130(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint uVar8;
  undefined4 uVar9;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  puVar6 = DAT_000510d4;
  (*DAT_00051100)(DAT_000510d4,0,0x31c);
  iVar5 = DAT_000510d8;
  (*DAT_00051104)(DAT_000510d8 + 0x1d0,0,0x24);
  (*DAT_00051108)(DAT_000510dc,0,0x178);
  uVar2 = (*DAT_0005110c)(DAT_000510e0,4,1,0,DAT_000510e4);
  *puVar6 = uVar2;
  (*DAT_00051110)(DAT_000510e8);
  uVar1 = DAT_000510f4;
  uVar2 = DAT_000510f0;
  puVar7 = (undefined4 *)(iVar5 + 0x1ac);
  puVar4 = (undefined1 *)(iVar5 + 0x1c4);
  iVar5 = 6;
  puVar6 = DAT_000510ec;
  do {
    uVar9 = *puVar6;
    *puVar4 = 6;
    uVar9 = (*DAT_00051114)(uVar2,0x82,0,uVar9,uVar1);
    iVar5 = iVar5 + -1;
    *puVar7 = uVar9;
    uVar9 = DAT_000510f8;
    puVar6 = puVar6 + 1;
    puVar4 = puVar4 + 1;
    puVar7 = puVar7 + 1;
  } while (iVar5 != 0);
  uStack_28 = 0x10000;
  uStack_2c = 1;
  uStack_24 = DAT_000510f8;
  (*DAT_00051118)(&uStack_2c);
  uStack_2c = 1;
  uStack_24 = uVar9;
  uStack_28 = 0x20000;
  (*DAT_0005111c)(&uStack_2c);
  (*DAT_00051120)(8);
  (*DAT_00051124)(8,DAT_000510fc);
  (*DAT_00051128)(8);
  uVar3 = 0;
  do {
    uVar8 = uVar3 + 2;
    if (uVar3 >> 2 == 0) {
      uVar8 = uVar3;
    }
    (*DAT_0005112c)(uVar8,uVar8);
    uVar3 = uVar3 + 1;
  } while (uVar3 != 6);
  return;
}


