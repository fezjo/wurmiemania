// 0086a364 FUN_0086a364 size=81

void FUN_0086a364(int param_1,int param_2)

{
  float *pfVar1;
  float *pfVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_2 + 8) < *(int *)(param_1 + 8)) {
    FUN_00804914("Assertion failure");
  }
  iVar4 = *(int *)(param_1 + 8);
  if (-1 < iVar4 + -1) {
    iVar3 = 0;
    do {
      pfVar1 = (float *)FUN_0086a568(param_2,iVar3);
      pfVar2 = (float *)FUN_0086a568(param_1,iVar3);
      FUN_0085fae4(pfVar2,pfVar1);
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return;
}

