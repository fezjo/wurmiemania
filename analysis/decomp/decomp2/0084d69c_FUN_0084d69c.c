// 0084d69c FUN_0084d69c size=24

undefined4 FUN_0084d69c(int param_1)

{
  if ((PTR_DAT_008c4104[0xd] == '\0') || (*(char *)(param_1 + 0x30) == '\0')) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

