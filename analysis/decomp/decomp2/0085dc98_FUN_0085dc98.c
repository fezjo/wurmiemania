// 0085dc98 FUN_0085dc98 size=39

void FUN_0085dc98(int *param_1)

{
  if (param_1[0x809] != 0) {
    (**(code **)(*param_1 + 0x14))();
    (**(code **)(*(int *)param_1[0x809] + 0x34))();
  }
  return;
}

