// 0081b1dc FUN_0081b1dc size=27

void FUN_0081b1dc(int param_1,char param_2)

{
  if ((param_2 != *(char *)(param_1 + 7)) || ((*(byte *)(param_1 + 4) & 4) == 0)) {
    *(byte *)(param_1 + 4) = *(byte *)(param_1 + 4) | 4;
    *(char *)(param_1 + 7) = param_2;
  }
  return;
}

