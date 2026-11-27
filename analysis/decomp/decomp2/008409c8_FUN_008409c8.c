// 008409c8 FUN_008409c8 size=36

void FUN_008409c8(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x1a5)) {
    *(char *)(param_1 + 0x1a5) = param_2;
    *(undefined1 *)(param_1 + 0x1a9) = 0;
    FUN_0083b254(param_1,0xb010,0,0);
  }
  return;
}

