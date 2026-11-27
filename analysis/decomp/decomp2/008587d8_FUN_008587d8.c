// 008587d8 FUN_008587d8 size=24

undefined4 FUN_008587d8(int param_1)

{
  if ((PTR_DAT_008c4104[0xd] == '\0') || (*(char *)(param_1 + 0x34) != '\x01')) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

