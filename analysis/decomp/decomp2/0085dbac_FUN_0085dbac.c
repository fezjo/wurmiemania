// 0085dbac FUN_0085dbac size=90

undefined4 FUN_0085dbac(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x2024) != 0) {
    *(undefined4 *)(param_1 + 0xc) = 0x18;
    *(undefined4 *)(param_1 + 0x10) = 0x10;
    *(undefined4 *)(param_1 + 0x1c) = 0;
    *(int *)(param_1 + 0x20) = param_1 + 0x24;
    (**(code **)(**(int **)(param_1 + 0x2024) + 0x10))();
    iVar1 = (**(code **)(**(int **)(param_1 + 0x2024) + 0x2c))();
    if (iVar1 != 0) {
      return 0;
    }
  }
  return 1;
}

