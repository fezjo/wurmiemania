// 0084d07c FUN_0084d07c size=18

undefined4 FUN_0084d07c(int param_1)

{
  if ((*(char *)(param_1 + 0x40) == '\0') && (*(int *)(param_1 + 0x48) == 0)) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

