// 00834c1c FUN_00834c1c size=25

void FUN_00834c1c(int param_1)

{
  *(undefined1 *)(param_1 + 0xc) = 0;
  *(undefined1 *)(param_1 + 0xd) = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  EnumWindows(FUN_00834b68,param_1);
  return;
}

