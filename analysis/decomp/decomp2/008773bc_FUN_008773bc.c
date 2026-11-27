// 008773bc FUN_008773bc size=22

void FUN_008773bc(int param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = 0;
  }
  if (param_2 != *(int *)(param_1 + 0x10)) {
    *(int *)(param_1 + 0x10) = param_2;
    FUN_00877210(param_1);
  }
  return;
}

