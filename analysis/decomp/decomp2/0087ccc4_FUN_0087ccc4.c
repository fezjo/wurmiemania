// 0087ccc4 FUN_0087ccc4 size=55

void FUN_0087ccc4(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar4;
  int iVar5;
  
  iVar1 = FUN_0087d104((int)param_1);
  uVar3 = extraout_ECX;
  uVar4 = extraout_EDX;
  if (-1 < iVar1 + -1) {
    iVar5 = 0;
    do {
      piVar2 = (int *)FUN_0087d0e4((int)param_1,iVar5);
      FUN_0087ccc4(piVar2);
      iVar5 = iVar5 + 1;
      iVar1 = iVar1 + -1;
      uVar3 = extraout_ECX_00;
      uVar4 = extraout_EDX_00;
    } while (iVar1 != 0);
  }
  FUN_00803d80(param_1,uVar4,uVar3);
  return;
}

