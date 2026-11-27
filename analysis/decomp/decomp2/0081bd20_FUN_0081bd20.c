// 0081bd20 FUN_0081bd20 size=67

void FUN_0081bd20(int *param_1,int param_2,int param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar1;
  int local_c;
  
  local_c = param_3;
  local_c = FUN_0081b84c(param_1);
  local_c = local_c - param_2;
  iVar1 = param_2 + -4 >> 0x1f;
  FUN_0081b86c(param_1,iVar1,extraout_ECX,param_2 + -4,iVar1);
  FUN_0081bab0(param_1,&local_c,4);
  iVar1 = local_c + param_2 >> 0x1f;
  FUN_0081b86c(param_1,iVar1,extraout_ECX_00,local_c + param_2,iVar1);
  return;
}

