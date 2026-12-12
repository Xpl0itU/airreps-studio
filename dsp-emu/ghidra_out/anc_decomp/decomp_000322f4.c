
/* WARNING: Control flow encountered bad instruction data */

undefined4 FUN_000322f4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = DAT_000322c0;
  if (*(short *)(DAT_000322c0 + 4) == 0) {
    iVar1 = (*DAT_000322dc)(0x600);
    *(int *)(iVar2 + 0x24) = iVar1;
    if (iVar1 == 0) {
      (*DAT_000322ec)(DAT_000322c4,DAT_000322c8,0x45a);
      return 0;
    }
    (*DAT_000322e0)(iVar1,0,0x600);
  }
  iVar2 = *(int *)(iVar2 + 0x28);
  if (iVar2 != 0) {
    if (*(int *)(iVar2 + 8) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  iVar2 = (*DAT_000322e4)();
  if (iVar2 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  (*DAT_000322f0)(DAT_000322cc,DAT_000322d0,0);
  return 0;
}


