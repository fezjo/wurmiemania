// 0086a244 FUN_0086a244 size=38

void FUN_0086a244(int param_1)

{
  float *pfVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      pfVar1 = (float *)FUN_0086a568(param_1,iVar3);
      FUN_00860220(pfVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

