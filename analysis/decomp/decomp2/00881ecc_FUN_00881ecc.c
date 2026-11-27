// 00881ecc FUN_00881ecc size=52

void FUN_00881ecc(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x20) != 0) {
    FUN_0088235c(param_1);
    FUN_0080de98((undefined4 *)(param_1 + 0x20));
    iVar1 = *(int *)(param_1 + 0x130);
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x5c) != 0)) {
      FUN_00880df0(*(int *)(iVar1 + 0x5c),param_1);
    }
  }
  return;
}

