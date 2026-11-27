// 008409f8 FUN_008409f8 size=33

int FUN_008409f8(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x30) == 0) {
    return -1;
  }
  iVar1 = FUN_00819390(*(int *)(*(int *)(param_1 + 0x30) + 0x194),param_1);
  return iVar1;
}

