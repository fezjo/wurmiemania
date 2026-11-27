// 0088df08 FUN_0088df08 size=43

int FUN_0088df08(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0082819c(*(int *)(param_1 + 0x34));
  if (iVar1 < 1) {
    return 0;
  }
  iVar1 = FUN_0082819c(*(int *)(param_1 + 0x34));
  return (iVar1 + *(int *)(param_1 + 0x40)) / (*(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x38));
}

