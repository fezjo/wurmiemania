// 00882334 FUN_00882334 size=39

void FUN_00882334(int *param_1,int param_2,int param_3,int param_4,int param_5)

{
  param_1[0x3f] = param_2;
  param_1[0x40] = param_3;
  param_1[0x41] = param_5;
  param_1[0x42] = param_4;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

