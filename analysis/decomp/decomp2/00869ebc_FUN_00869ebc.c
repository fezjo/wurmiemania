// 00869ebc FUN_00869ebc size=70

void FUN_00869ebc(int param_1,int *param_2)

{
  FUN_00868654(param_1,(int)param_2);
  (**(code **)(*param_2 + 8))(param_2,0);
  (**(code **)(*param_2 + 8))(param_2,*(undefined4 *)(param_1 + 8));
  (**(code **)(*param_2 + 8))(param_2,*(undefined4 *)(param_1 + 0x20));
  if (0 < *(int *)(param_1 + 8)) {
    (**(code **)(*param_2 + 4))
              (param_2,*(undefined4 *)(param_1 + 0x1c),
               *(int *)(param_1 + 8) * *(int *)(param_1 + 0x20));
  }
  return;
}

