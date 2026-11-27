// 00845d98 FUN_00845d98 size=71

void FUN_00845d98(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = FUN_00845d28(param_1);
  if (-1 < iVar3) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x5c) + 0x30);
    iVar2 = piVar1[2];
    if (param_2 < 0) {
      param_2 = 0;
    }
    if (iVar2 <= param_2) {
      param_2 = iVar2 + -1;
    }
    if (iVar3 != param_2) {
      FUN_008191d4(piVar1,iVar3);
      FUN_008193b0(*(int **)(*(int *)(param_1 + 0x5c) + 0x30),param_2,param_1);
    }
  }
  return;
}

