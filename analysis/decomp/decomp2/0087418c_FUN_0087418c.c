// 0087418c FUN_0087418c size=37

void FUN_0087418c(int *param_1,int param_2,undefined4 param_3,float param_4)

{
  if ((float)param_1[param_2 + 6] != param_4) {
    param_1[param_2 + 6] = (int)param_4;
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  return;
}

