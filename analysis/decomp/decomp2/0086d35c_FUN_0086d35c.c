// 0086d35c FUN_0086d35c size=74

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_0086d35c(void)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  
  if (DAT_008c86bf != -1) {
    iVar3 = 0;
    puVar2 = &DAT_008c85c0;
    do {
      iVar1 = FUN_008617f0();
      *puVar2 = (char)iVar1;
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar3 != 0x100);
  }
  return &DAT_008c85c0;
}

