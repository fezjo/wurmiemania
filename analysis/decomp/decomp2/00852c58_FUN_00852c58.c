// 00852c58 FUN_00852c58 size=43

void FUN_00852c58(int *param_1,int param_2)

{
  if ((*(byte *)(param_1 + 0x15) & 8) == 0) {
    FUN_00839b1c(param_1,param_2);
    return;
  }
  param_1[0x9b] = param_2;
  *(byte *)(param_1 + 0x26) = DAT_00852c84 | *(byte *)(param_1 + 0x26);
  return;
}

