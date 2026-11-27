// 00821edc FUN_00821edc size=10

void FUN_00821edc(int param_1)

{
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xfffe;
  return;
}

