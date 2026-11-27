// 0085cea4 FUN_0085cea4 size=27

void FUN_0085cea4(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x28)) {
    *(char *)(param_1 + 0x28) = param_2;
    FUN_0085d078(param_1);
    FUN_0085cb64(param_1);
  }
  return;
}

