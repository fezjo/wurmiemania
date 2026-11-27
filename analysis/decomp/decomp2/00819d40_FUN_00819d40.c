// 00819d40 FUN_00819d40 size=21

int FUN_00819d40(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 4) == 0) {
    return -1;
  }
  iVar1 = FUN_00819390(*(int *)(*(int *)(param_1 + 4) + 8),param_1);
  return iVar1;
}

