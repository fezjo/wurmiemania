// 00888d0c FUN_00888d0c size=39

void FUN_00888d0c(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if ((float)param_1[0x28] != param_4) {
    param_1[0x28] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

