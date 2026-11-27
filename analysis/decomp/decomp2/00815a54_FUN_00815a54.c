// 00815a54 FUN_00815a54 size=61

void FUN_00815a54(int *param_1,undefined4 *param_2,int *param_3)

{
  char cVar1;
  
  cVar1 = **(char **)*param_2;
  if (cVar1 == '\x05') {
    FUN_008158b4(param_1,(int)param_2,param_3);
    return;
  }
  if (cVar1 == '\n') {
    FUN_00815924(param_1,(int)param_2,param_3);
    return;
  }
  if (cVar1 == '\v') {
    FUN_008159a4(param_1,param_2,param_3);
    return;
  }
  FUN_00804934(param_3);
  return;
}

