// 00831bfc FUN_00831bfc size=24

undefined4 FUN_00831bfc(int param_1)

{
  if (((*(char *)(param_1 + 5) == '\0') || (*(char *)(param_1 + 6) == '\0')) ||
     (*(char *)(param_1 + 4) == '\0')) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

