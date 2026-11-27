// 00880e90 FUN_00880e90 size=24

undefined4 FUN_00880e90(int param_1)

{
  if (((*(int *)(param_1 + 0x30) == 0) && ((*(byte *)(param_1 + 0x1c) & 1) == 0)) &&
     ((*(byte *)(param_1 + 0x1c) & 8) == 0)) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

