// 00833910 FUN_00833910 size=39

void FUN_00833910(int *param_1,undefined4 param_2,undefined4 param_3)

{
  if ((char)param_2 != *(char *)((int)param_1 + 0x16f)) {
    *(char *)((int)param_1 + 0x16f) = (char)param_2;
    FUN_00803d80(param_1,param_2,param_3);
    (**(code **)(*param_1 + 0x7c))();
  }
  return;
}

