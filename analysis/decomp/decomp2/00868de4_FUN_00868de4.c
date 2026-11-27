// 00868de4 FUN_00868de4 size=38

void FUN_00868de4(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x10)) {
    if (param_2 < *(int *)(param_1 + 0xc)) {
      *(int *)(param_1 + 0xc) = param_2;
    }
    FUN_0080277c((int *)(param_1 + 8),param_2 << 2);
    *(int *)(param_1 + 0x10) = param_2;
  }
  return;
}

