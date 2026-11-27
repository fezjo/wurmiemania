// 0083d5b8 FUN_0083d5b8 size=31

int FUN_0083d5b8(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (*(int *)(param_1 + 0x198) != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x198) + 8);
  }
  if (*(int *)(param_1 + 0x19c) != 0) {
    iVar1 = iVar1 + *(int *)(*(int *)(param_1 + 0x19c) + 8);
  }
  return iVar1;
}

