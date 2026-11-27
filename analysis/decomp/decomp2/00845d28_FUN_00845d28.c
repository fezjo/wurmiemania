// 00845d28 FUN_00845d28 size=21

int FUN_00845d28(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x5c) == 0) {
    return -1;
  }
  iVar1 = FUN_00819390(*(int *)(*(int *)(param_1 + 0x5c) + 0x30),param_1);
  return iVar1;
}

