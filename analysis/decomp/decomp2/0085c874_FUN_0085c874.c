// 0085c874 FUN_0085c874 size=36

undefined4 FUN_0085c874(int param_1)

{
  if ((*(char *)(param_1 + 0x28) == '\0') ||
     ((*(int *)(*(int *)(param_1 + 0x4c) + 0x90) == 0 &&
      (param_1 = *(int *)(param_1 + 0x50), *(int *)(param_1 + 0x90) == 0)))) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

