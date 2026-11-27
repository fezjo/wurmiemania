// 0081b584 FUN_0081b584 size=82

void FUN_0081b584(int *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  if ((char)param_1[7] != '\0') {
    FUN_0081a784(param_1,(undefined4 *)PTR_PTR_008c3d54,0);
  }
  if ((param_2 < 0) || (param_1[5] < param_2)) {
    FUN_0081a784(param_1,(undefined4 *)PTR_PTR_008c3f74,param_2);
  }
  (**(code **)(*param_1 + 0x88))(param_1,param_2,param_3,param_4);
  return;
}

