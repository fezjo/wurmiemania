// 008194f0 FUN_008194f0 size=44

void FUN_008194f0(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1[2] + -1;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_00819334(param_1,iVar2);
      if (iVar1 == 0) {
        FUN_008191d4(param_1,iVar2);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  return;
}

