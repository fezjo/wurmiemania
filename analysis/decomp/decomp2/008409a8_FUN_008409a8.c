// 008409a8 FUN_008409a8 size=29

void FUN_008409a8(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x16c)) {
    *(int *)(param_1 + 0x16c) = param_2;
    FUN_0083b254(param_1,0xb03b,0,0);
  }
  return;
}

