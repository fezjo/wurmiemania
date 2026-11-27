// 00880c90 FUN_00880c90 size=53

void FUN_00880c90(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
  if (-1 < iVar3 + -1) {
    iVar2 = 0;
    do {
      iVar1 = *(int *)(*(int *)(param_1 + 0x40) + 8);
      if (*(int *)(iVar1 + iVar2 * 4) == 0) {
        *(int *)(iVar1 + iVar2 * 4) = param_2;
        *(int *)(param_2 + 0x90) = iVar2 + 0x4000;
        return;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

