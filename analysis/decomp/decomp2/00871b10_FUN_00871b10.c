// 00871b10 FUN_00871b10 size=43

void FUN_00871b10(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x10);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  iVar2 = iVar2 >> 2;
  if (-1 < iVar2 + -1) {
    iVar1 = 0;
    do {
      *(char *)(*(int *)(param_1 + 4) + 3 + iVar1 * 4) =
           -1 - *(char *)(*(int *)(param_1 + 4) + 3 + iVar1 * 4);
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

