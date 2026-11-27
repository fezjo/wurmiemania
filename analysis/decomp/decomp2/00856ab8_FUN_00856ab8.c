// 00856ab8 FUN_00856ab8 size=41

void FUN_00856ab8(int param_1,int param_2)

{
  if ((((*(byte *)(param_1 + 0x1c) & 0x10) == 0) && (DAT_008c2d54 != 0)) &&
     ((*(char *)(param_1 + 0x2e0) != '\0' || (*(char *)(param_1 + 0x2e8) != '\0')))) {
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x80000;
  }
  return;
}

