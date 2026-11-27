// 0088027c FUN_0088027c size=49

void FUN_0088027c(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x98)) {
    *(char *)(param_1 + 0x98) = param_2;
    if (param_2 == '\0') {
      *(byte *)(param_1 + 0x3c) = DAT_008802b0 | *(byte *)(param_1 + 0x3c);
    }
    else {
      *(byte *)(param_1 + 0x3c) = ~DAT_008802b0 & *(byte *)(param_1 + 0x3c);
    }
  }
  return;
}

