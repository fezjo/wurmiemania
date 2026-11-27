// 0080bbcc FUN_0080bbcc size=74

void FUN_0080bbcc(LCID param_1,LCTYPE param_2,undefined4 *param_3,int *param_4)

{
  int iVar1;
  CHAR local_104 [256];
  
  iVar1 = GetLocaleInfoA(param_1,param_2,local_104,0x100);
  if (iVar1 < 1) {
    FUN_00804988(param_4,param_3);
  }
  else {
    FUN_00804a24(param_4,(undefined4 *)local_104,iVar1 - 1);
  }
  return;
}

