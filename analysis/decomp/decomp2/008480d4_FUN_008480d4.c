// 008480d4 FUN_008480d4 size=31

void FUN_008480d4(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if (0 < param_1[0x17]) {
    param_1[0x17] = param_1[0x17] + -1;
  }
  if ((char)param_1[0x16] != '\0') {
    *(undefined1 *)(param_1 + 0x16) = 0;
    FUN_00803d80(param_1,param_2,param_3);
  }
  return;
}

