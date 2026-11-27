// 0085724c FUN_0085724c size=25

int FUN_0085724c(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x58) + 8);
  if (iVar1 == 0) {
    iVar1 = (**(code **)PTR_DAT_008c3cd8)();
    return iVar1;
  }
  return iVar1;
}

