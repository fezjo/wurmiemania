// 0087ec50 FUN_0087ec50 size=71

void FUN_0087ec50(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != param_1[0x17]) {
    if (param_1[0x17] != 0) {
      FUN_0087ccc4(param_1);
    }
    param_1[0x17] = param_2;
    if ((param_1[0x18] != 0) && (iVar2 = *(int *)(param_1[0x18] + 0xc), -1 < iVar2 + -1)) {
      iVar3 = 0;
      do {
        piVar1 = (int *)FUN_0087d0e4((int)param_1,iVar3);
        FUN_0087ec50(piVar1,param_1[0x17]);
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

