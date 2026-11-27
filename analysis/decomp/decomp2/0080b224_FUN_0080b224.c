// 0080b224 FUN_0080b224 size=85

void FUN_0080b224(int *param_1,byte *param_2,undefined4 param_3)

{
  undefined4 local_104 [64];
  
  if (param_2 == (byte *)0x0) {
    FUN_0080aa70(&DAT_0080b27c,0,param_3,(int)(local_104 + 0x40));
  }
  else {
    FUN_0080aa70(param_2,param_2,param_3,(int)(local_104 + 0x40));
  }
  FUN_00804a24(param_1,local_104,0);
  return;
}

