// 00842b0c FUN_00842b0c size=57

void FUN_00842b0c(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  FUN_00842af8(param_1,param_2);
  for (iVar1 = *(int *)(param_1 + 8); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0xc)) {
    iVar2 = FUN_008425a8(iVar1);
    if (0 < iVar2) {
      iVar2 = FUN_00842afc(iVar1);
      FUN_00842b0c(iVar2,param_2);
    }
  }
  return;
}

