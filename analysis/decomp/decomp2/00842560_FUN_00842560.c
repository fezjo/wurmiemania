// 00842560 FUN_00842560 size=33

undefined4 FUN_00842560(int param_1)

{
  if (((*(int *)(param_1 + 0x14) == 0) || (*(char *)(*(int *)(param_1 + 0x14) + 0x10) == '\0')) &&
     ((param_1 != *(int *)(*(int *)(param_1 + 0x1c) + 100) || (*(char *)(param_1 + 0x10) == '\0'))))
  {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

