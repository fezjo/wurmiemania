// 0083a24c FUN_0083a24c size=27

void FUN_0083a24c(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x70)) {
    *(int *)(param_1 + 0x70) = param_2;
    *(undefined1 *)(param_1 + 0x5a) = 0;
    FUN_0083b254(param_1,0xb00d,0,0);
  }
  return;
}

