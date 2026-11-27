// 00840a1c FUN_00840a1c size=89

void FUN_00840a1c(int param_1,short param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = FUN_008409f8(param_1);
  iVar3 = (int)(short)iVar3;
  if (-1 < iVar3) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x30) + 0x194);
    iVar2 = piVar1[2];
    if (param_2 < 0) {
      param_2 = 0;
    }
    if (iVar2 <= param_2) {
      param_2 = (short)iVar2 + -1;
    }
    if (iVar3 != param_2) {
      FUN_008191d4(piVar1,iVar3);
      FUN_008193b0(*(int **)(*(int *)(param_1 + 0x30) + 0x194),(int)param_2,param_1);
    }
  }
  return;
}

