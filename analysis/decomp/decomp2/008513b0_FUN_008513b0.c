// 008513b0 FUN_008513b0 size=23

void FUN_008513b0(int param_1,int param_2)

{
  *(int *)(param_1 + 0x10) = param_2;
  if (param_2 < 0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  FUN_008518f0(*(int *)(param_1 + 4));
  return;
}

