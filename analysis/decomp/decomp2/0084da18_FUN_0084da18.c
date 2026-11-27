// 0084da18 FUN_0084da18 size=18

void FUN_0084da18(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0xc]) {
    *(char *)(param_1 + 0xc) = param_2;
    *(undefined1 *)((int)param_1 + 0x41) = 0;
    FUN_0084d318(param_1);
  }
  return;
}

