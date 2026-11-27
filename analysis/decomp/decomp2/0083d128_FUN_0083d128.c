// 0083d128 FUN_0083d128 size=29

void FUN_0083d128(int param_1)

{
  *(short *)(param_1 + 0x160) = *(short *)(param_1 + 0x160) + -1;
  if ((*(short *)(param_1 + 0x160) == 0) && ((*(byte *)(param_1 + 0x54) & 0x10) != 0)) {
    FUN_0083d148((int *)param_1);
  }
  return;
}

