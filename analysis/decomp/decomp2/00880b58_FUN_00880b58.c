// 00880b58 FUN_00880b58 size=39

void FUN_00880b58(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if ((float)param_1[0x2a] != param_4) {
    param_1[0x2a] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

