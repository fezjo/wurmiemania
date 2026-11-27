// 0085cef8 FUN_0085cef8 size=20

void FUN_0085cef8(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x38)) {
    *(int *)(param_1 + 0x38) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

