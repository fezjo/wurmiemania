// 0086a048 FUN_0086a048 size=25

undefined4 FUN_0086a048(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x14) == 0) {
    iVar1 = FUN_0080273c(*(int *)(param_1 + 0x20));
    *(int *)(param_1 + 0x14) = iVar1;
  }
  return *(undefined4 *)(param_1 + 0x14);
}

