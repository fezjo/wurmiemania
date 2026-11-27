// 0083a2b8 FUN_0083a2b8 size=25

void FUN_0083a2b8(int param_1,short param_2)

{
  if (param_2 != *(short *)(param_1 + 0x78)) {
    *(short *)(param_1 + 0x78) = param_2;
    FUN_0083b254(param_1,0xb00f,0,0);
  }
  return;
}

