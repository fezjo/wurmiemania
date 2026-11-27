// 00852c28 FUN_00852c28 size=43

void FUN_00852c28(int *param_1,int param_2)

{
  if ((*(byte *)(param_1 + 0x15) & 8) == 0) {
    FUN_00839ad8(param_1,param_2);
    return;
  }
  param_1[0x9a] = param_2;
  *(byte *)(param_1 + 0x26) = DAT_00852c54 | *(byte *)(param_1 + 0x26);
  return;
}

