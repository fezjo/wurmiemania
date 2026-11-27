// 00880b30 FUN_00880b30 size=39

void FUN_00880b30(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if ((float)param_1[0x29] != param_4) {
    param_1[0x29] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

