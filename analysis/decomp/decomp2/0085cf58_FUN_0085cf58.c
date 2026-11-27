// 0085cf58 FUN_0085cf58 size=33

void FUN_0085cf58(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x48)) {
    *(int *)(param_1 + 0x48) = param_2;
    FUN_0085d078(param_1);
    FUN_0085cc44(param_1);
  }
  return;
}

