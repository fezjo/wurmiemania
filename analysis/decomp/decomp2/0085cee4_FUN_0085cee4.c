// 0085cee4 FUN_0085cee4 size=20

void FUN_0085cee4(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x30)) {
    *(int *)(param_1 + 0x30) = param_2;
    FUN_0085cc44(param_1);
  }
  return;
}

