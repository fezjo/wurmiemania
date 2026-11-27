// 00893814 FUN_00893814 size=47

void FUN_00893814(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x44)) {
    if (param_2 < 1) {
      *(undefined4 *)(param_1 + 0x44) = 0;
    }
    else {
      *(int *)(param_1 + 0x44) = param_2;
    }
    FUN_0080277c((int *)(param_1 + 0x34),*(int *)(param_1 + 0x44) * 0x2c);
    if (*(int *)(param_1 + 0x44) < *(int *)(param_1 + 100)) {
      *(int *)(param_1 + 100) = *(int *)(param_1 + 0x44);
    }
  }
  return;
}

