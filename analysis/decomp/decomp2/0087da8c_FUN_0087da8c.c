// 0087da8c FUN_0087da8c size=18

undefined4 FUN_0087da8c(int param_1)

{
  if ((*(int *)(param_1 + 0x68) == 0) && ((*(byte *)(param_1 + 0x1c) & 2) == 0)) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

