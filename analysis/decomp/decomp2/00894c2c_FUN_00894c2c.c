// 00894c2c FUN_00894c2c size=92

void FUN_00894c2c(int param_1,int param_2,undefined4 param_3,double param_4)

{
  bool bVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  int extraout_EDX_00;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 4);
  bVar1 = false;
  iVar2 = param_2;
  if (iVar3 != 0) {
    while ((iVar3 != 0 && (!bVar1))) {
      if (param_2 == *(int *)(iVar3 + 0x20)) {
        FUN_00888ce4(*(int **)(iVar3 + 0x38),iVar2,param_3,
                     (float)*(int *)(iVar3 + 0x14) * (float)*(double *)(iVar3 + 0x28) *
                     (float)param_4);
        FUN_00888cbc(*(int **)(iVar3 + 0x38),extraout_EDX,extraout_ECX,
                     (float)*(int *)(iVar3 + 0x10) * (float)*(double *)(iVar3 + 0x28) *
                     (float)param_4);
        bVar1 = true;
        param_3 = extraout_ECX_00;
        iVar2 = extraout_EDX_00;
      }
      else {
        iVar3 = *(int *)(iVar3 + 4);
      }
    }
  }
  return;
}

