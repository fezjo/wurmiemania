// 0084bad8 FUN_0084bad8 size=18

void FUN_0084bad8(int *param_1,short param_2)

{
  if (param_2 != (short)param_1[0x18]) {
    *(short *)(param_1 + 0x18) = param_2;
    (**(code **)(*param_1 + 0x3c))(param_1,1);
  }
  return;
}

