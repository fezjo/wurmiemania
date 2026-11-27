// 00840864 FUN_00840864 size=36

void FUN_00840864(int *param_1)

{
  if (param_1[0x60] == 0) {
    if ((int *)param_1[0xc] != (int *)0x0) {
      FUN_00840864((int *)param_1[0xc]);
    }
    (**(code **)(*param_1 + 0x94))();
  }
  return;
}

