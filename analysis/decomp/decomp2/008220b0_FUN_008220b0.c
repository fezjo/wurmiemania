// 008220b0 FUN_008220b0 size=14

undefined4 FUN_008220b0(int param_1)

{
  if (*(int *)(param_1 + 0x10) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x10) + 8);
}

