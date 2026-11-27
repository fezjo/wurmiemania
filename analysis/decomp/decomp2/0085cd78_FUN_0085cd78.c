// 0085cd78 FUN_0085cd78 size=20

void FUN_0085cd78(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x14)) {
    *(int *)(param_1 + 0x14) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

