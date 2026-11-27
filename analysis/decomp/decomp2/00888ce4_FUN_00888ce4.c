// 00888ce4 FUN_00888ce4 size=39

void FUN_00888ce4(int *param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  if ((float)param_1[0x27] != param_4) {
    param_1[0x27] = (int)param_4;
    (**(code **)(*param_1 + 0x34))();
  }
  return;
}

