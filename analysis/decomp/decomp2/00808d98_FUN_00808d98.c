// 00808d98 FUN_00808d98 size=29

bool FUN_00808d98(byte *param_1,uint *param_2,int param_3)

{
  uint uVar1;
  int local_c;
  
  local_c = param_3;
  uVar1 = FUN_008035a4(param_1,&local_c);
  *param_2 = uVar1;
  return local_c == 0;
}

