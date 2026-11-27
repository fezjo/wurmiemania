// 0081951c FUN_0081951c size=58

void FUN_0081951c(undefined4 *param_1,int param_2)

{
  if ((param_2 < (int)param_1[2]) || (0x7ffffff < param_2)) {
    FUN_00819270(*param_1,(undefined4 *)PTR_PTR_008c3e38,param_2);
  }
  if (param_2 != param_1[3]) {
    FUN_0080277c(param_1 + 1,param_2 << 2);
    param_1[3] = param_2;
  }
  return;
}

