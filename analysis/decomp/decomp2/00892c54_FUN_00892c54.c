// 00892c54 FUN_00892c54 size=39

void FUN_00892c54(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0081a0a0(*(int *)(param_1 + 0x4c));
  iVar1 = iVar1 + -1;
  if (-1 < iVar1) {
    do {
      FUN_0081a364(*(int **)(param_1 + 0x4c),iVar1);
      iVar1 = iVar1 + -1;
    } while (iVar1 != -1);
  }
  return;
}

