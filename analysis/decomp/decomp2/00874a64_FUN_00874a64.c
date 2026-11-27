// 00874a64 FUN_00874a64 size=52

void FUN_00874a64(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  (**(code **)(*piVar1 + 0x2c))();
  FUN_00803b84((int *)piVar1[0xb]);
  FUN_00874564(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

