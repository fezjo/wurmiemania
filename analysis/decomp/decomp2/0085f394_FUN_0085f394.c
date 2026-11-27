// 0085f394 FUN_0085f394 size=49

void FUN_0085f394(int *param_1)

{
  if (*param_1 != 0) {
    FUN_008062d4(param_1);
    DAT_008c7ee4 = DAT_008c7ee4 + -1;
    if (DAT_008c7ee4 < 1) {
      DAT_008c7ee4 = 0;
      FUN_008062d4(&DAT_008c7ee0);
    }
  }
  return;
}

