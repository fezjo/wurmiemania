// 0089498c FUN_0089498c size=74

void FUN_0089498c(int param_1)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(param_1 + 4);
  bVar2 = true;
  do {
    iVar4 = 0;
    bVar1 = false;
    while (iVar3 != 0) {
      if (*(int *)(iVar3 + 0x34) == 2) {
        bVar1 = true;
        FUN_00894bb8(param_1,iVar4);
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(iVar3 + 4);
      }
      iVar4 = iVar4 + 1;
    }
    iVar3 = *(int *)(param_1 + 4);
    if (!bVar1) {
      bVar2 = false;
    }
  } while (bVar2);
  return;
}

