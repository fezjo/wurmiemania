// 00880188 FUN_00880188 size=28

void FUN_00880188(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x26]) {
    *(char *)(param_1 + 0x26) = param_2;
    (**(code **)(*param_1 + 0x34))(param_1,param_1);
  }
  return;
}

