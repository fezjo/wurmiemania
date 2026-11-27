// 0087dfc0 FUN_0087dfc0 size=65

void FUN_0087dfc0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (DAT_0087e004 != (*(byte *)(param_1 + 0x54) & DAT_0087e004)) {
    *(byte *)(param_1 + 0x54) = DAT_0087e004 | *(byte *)(param_1 + 0x54);
    iVar2 = *(int *)(param_1 + 0x60);
    if (iVar2 != 0) {
      iVar1 = *(int *)(iVar2 + 8);
      iVar2 = *(int *)(iVar2 + 0xc);
      if (-1 < iVar2 + -1) {
        iVar3 = 0;
        do {
          FUN_0087dfc0(*(int *)(iVar1 + iVar3 * 4));
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
    }
  }
  return;
}

