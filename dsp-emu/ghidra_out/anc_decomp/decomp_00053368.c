
undefined4 FUN_00053368(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined4 extraout_a3;
  undefined4 uVar6;
  
  puVar1 = DAT_00053328;
  puVar4 = (undefined *)(*(code *)*DAT_00053328)();
  uVar5 = (*(code *)puVar1[4])();
  (*DAT_00053350)(1,DAT_0005332c,2,uVar5,puVar4);
  uVar5 = DAT_00053334;
  iVar2 = DAT_00053330;
  if (*(int *)(DAT_00053330 + 0x31c) == 0) {
    (*DAT_00053358)(DAT_00053334,0,PTR_DAT_00053338);
    puVar3 = PTR_DAT_0005333c;
    *(undefined4 *)(iVar2 + 0x31c) = uVar5;
    uVar5 = DAT_00053340;
    uVar6 = extraout_a3;
    if (puVar3 <= puVar4) {
      (*DAT_0005335c)(DAT_00053340,DAT_00053344,0x196);
      return 0;
    }
  }
  else {
    uVar5 = 1;
    uVar6 = DAT_00053348;
    if (*(char *)(*(int *)(DAT_00053330 + 0x31c) + 5) != '\0') {
      (*DAT_00053354)(1,DAT_00053348,0);
      goto LAB_000533da;
    }
  }
  (*DAT_00053360)(uVar5,uVar6);
LAB_000533da:
  (*DAT_00053364)(1,DAT_0005334c,0);
  return 1;
}


