// 0086f6b8 FUN_0086f6b8 size=48

void FUN_0086f6b8(int param_1)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 8) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 8),iVar3);
      FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

