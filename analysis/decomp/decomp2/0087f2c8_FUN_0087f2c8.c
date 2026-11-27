// 0087f2c8 FUN_0087f2c8 size=48

void FUN_0087f2c8(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_0087cac0(piVar1,extraout_DL & 0xfc);
  FUN_00803b84((int *)piVar1[0x24]);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

