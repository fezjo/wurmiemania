// 00808db8 FUN_00808db8 size=32

bool FUN_00808db8(int param_1,uint *param_2,int param_3)

{
  uint uVar1;
  uint extraout_EDX;
  int local_c;
  
  local_c = param_3;
  uVar1 = FUN_00805830(param_1,&local_c);
  *param_2 = uVar1;
  param_2[1] = extraout_EDX;
  return local_c == 0;
}

